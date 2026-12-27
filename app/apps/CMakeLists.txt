# Copyright (c) 2020-2026, Arm Limited and Contributors
#
# SPDX-License-Identifier: Apache-2.0
#
# Licensed under the Apache License, Version 2.0 the "License";
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

cmake_minimum_required(VERSION 3.28...4.5)
project(apps)

# Generate apps.cpp

set(APP_INFO_LIST)

set(SAMPLE_INCLUDE_FILES)
set(SAMPLE_FACTORY_DECLS)
set(SAMPLE_INFO_LIST)

foreach(SAMPLE_ID ${TOTAL_SAMPLE_ID_LIST})
    if ("${VKB_${SAMPLE_ID}}" AND TARGET ${SAMPLE_ID})
        get_target_property(SAMPLE_CATEGORY ${SAMPLE_ID} SAMPLE_CATEGORY)
        get_target_property(SAMPLE_AUTHOR ${SAMPLE_ID} SAMPLE_AUTHOR)
        get_target_property(SAMPLE_NAME ${SAMPLE_ID} SAMPLE_NAME)
        get_target_property(SAMPLE_DESCRIPTION ${SAMPLE_ID} SAMPLE_DESCRIPTION)
        get_target_property(SAMPLE_TAGS ${SAMPLE_ID} SAMPLE_TAGS)

        # Ensure we send in an empty C++ string as the vendor category, rather than a string with a space
        set(INCLUDE_DIR ${SAMPLE_CATEGORY}/${SAMPLE_ID})

        set(SAMPLE_TAGS_VECTOR)

        list(JOIN SAMPLE_TAGS "\", \"" SAMPLE_TAGS_VECTOR)

        # Forward-declare factories whose return type is already complete in the framework base headers,
        # avoiding pulling all 100+ sample headers into apps.cpp; fall back to #include for derived returns.
        set(SAMPLE_HEADER "${CMAKE_SOURCE_DIR}/samples/${INCLUDE_DIR}/${SAMPLE_ID}.h")
        set(SAMPLE_FACTORY_DECL "")
        if(EXISTS "${SAMPLE_HEADER}")
            file(READ "${SAMPLE_HEADER}" _sample_header_contents)
            if(_sample_header_contents MATCHES "std::unique_ptr<(vkb::Application|vkb::VulkanSampleC|vkb::VulkanSampleCpp|vkb::VulkanSample<vkb::BindingType::(C|Cpp)>|ApiVulkanSample|HPPApiVulkanSample)>[ \t\r\n]+create_${SAMPLE_ID}[ \t\r\n]*\\([ \t\r\n]*\\)[ \t\r\n]*;")
                set(SAMPLE_FACTORY_DECL "std::unique_ptr<${CMAKE_MATCH_1}> create_${SAMPLE_ID}()")
            endif()
        endif()

        if(SAMPLE_FACTORY_DECL)
            list(APPEND SAMPLE_FACTORY_DECLS "${SAMPLE_FACTORY_DECL}")
        else()
            list(APPEND SAMPLE_INCLUDE_FILES "#include \"${INCLUDE_DIR}/${SAMPLE_ID}.h\"")
        endif()
        list(APPEND SAMPLE_INFO_LIST "\tSampleInfo{\"${SAMPLE_ID}\", create_${SAMPLE_ID}, \"${SAMPLE_CATEGORY}\"\, \"${SAMPLE_AUTHOR}\"\, \"${SAMPLE_NAME}\"\, \"${SAMPLE_DESCRIPTION}\", {\"${SAMPLE_TAGS_VECTOR}\"}},")
        list(APPEND APP_INFO_LIST "\tAppInfo{\"${SAMPLE_ID}\", create_${SAMPLE_ID}},")
    endif()
endforeach()

list(JOIN SAMPLE_INCLUDE_FILES "\n" SAMPLE_INCLUDE_FILES)
if(SAMPLE_FACTORY_DECLS)
    list(JOIN SAMPLE_FACTORY_DECLS ";\n" SAMPLE_FACTORY_DECLS)
    if(SAMPLE_INCLUDE_FILES)
        set(SAMPLE_INCLUDE_FILES "${SAMPLE_INCLUDE_FILES}
${SAMPLE_FACTORY_DECLS};")
    else()
        set(SAMPLE_INCLUDE_FILES "${SAMPLE_FACTORY_DECLS};")
    endif()
endif()
if(VKB_BUILD_CXX_MODULES)
    set(APPS_MODULE_PREAMBLE [[module;

#include "common/vkb_module_prelude.h"
#if __has_include(<ktx.h>)
#include <ktx.h>
#endif

module vkb.platform;

import std.compat;
import glm;
import imgui;
import vulkan;
import vk_mem_alloc;
import vkb.core;
import vkb.filesystem;
import vkb.common;
import vkb.rendering;
import vkb.stats;]])
    if(SAMPLE_INCLUDE_FILES)
        set(SAMPLE_INCLUDE_FILES "extern \"C++\"
{
${SAMPLE_INCLUDE_FILES}
}")
    endif()
else()
    set(APPS_MODULE_PREAMBLE [[#include "apps.h"
#include "api_vulkan_sample.h"
#include "hpp_api_vulkan_sample.h"]])
endif()
list(JOIN SAMPLE_INFO_LIST "\n" SAMPLE_INFO_LIST)
list(JOIN APP_INFO_LIST "\n" APP_INFO_LIST)

configure_file(apps.cpp.in apps.cpp)

# Create apps library

set(SRC
    ${CMAKE_CURRENT_BINARY_DIR}/apps.cpp
)

add_library(${PROJECT_NAME} STATIC)
target_sources(${PROJECT_NAME} PRIVATE ${SRC})
set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_SCAN_FOR_MODULES ${VKB_BUILD_CXX_MODULES})

target_link_libraries(${PROJECT_NAME} PUBLIC
    $<IF:$<BOOL:${VKB_BUILD_CXX_MODULES}>,framework_module,framework>)
set_target_properties(${PROJECT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE ON)        # must match the PCH owner
if(VKB_USE_PCH AND NOT VKB_BUILD_CXX_MODULES)
    target_precompile_headers(${PROJECT_NAME} REUSE_FROM framework)
endif()
# apps.cpp includes "<category>/<sample>/<sample>.h"
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/samples)

# Link all samples.
# PRIVATE on purpose: apps.cpp is the only thing that needs the samples' headers, and the samples' include directories
# must not propagate to everything that links apps (that used to add ~200 -I paths to every compilation command).
# The static libraries are still passed to the linker of the final executable (CMake's $<LINK_ONLY:...>).
set(PROJECT_ID_LIST ${TOTAL_SAMPLE_ID_LIST})
foreach(ID ${PROJECT_ID_LIST})
    if(TARGET ${ID})
        get_target_property(TARGET_TYPE ${ID} TYPE)

        if(TARGET_TYPE STREQUAL "OBJECT_LIBRARY" OR TARGET_TYPE STREQUAL "STATIC_LIBRARY")
            target_link_libraries(${PROJECT_NAME} PRIVATE ${ID})
        endif()
    endif()
endforeach()

if (IOS)
    target_link_libraries(${PROJECT_NAME} PRIVATE
            "-framework UIKit"
            "-framework Foundation"
            "-framework CoreGraphics"
            "-framework Metal"
            "-framework QuartzCore"
            "-framework IOKit"
            "-framework IOSurface"
            )
endif ()

set_target_properties(apps PROPERTIES FOLDER "components")

