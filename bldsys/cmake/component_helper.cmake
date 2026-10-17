# Copyright (c) 2023-2025, Thomas Atkinson
#
# SPDX-License-Identifier: Apache-2.0
#
# Licensed under the Apache License, Version 2.0 the "License";
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

## Bucket target for all components
add_custom_target(vkb__components)
set_target_properties(vkb__components PROPERTIES FOLDER "CMake/CustomTargets")

# Create a new component
# Adds the component to the vkb__components target
# Automatically decides whether to create a static or interface library
# HEADERS under include/ form the component's public interface; any other headers are private to it
function(vkb__register_component)
    set(options)
    set(oneValueArgs NAME)
    set(multiValueArgs SRC HEADERS LINK_LIBS)

    cmake_parse_arguments(TARGET "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    if(TARGET_NAME STREQUAL "")
        message(FATAL_ERROR "NAME must be defined in vkb__register_comoponents")
    endif()

    set(TARGET "vkb__${TARGET_NAME}")
    set(TARGET_FOLDER "components")

    set(LINKAGE "UNKNOWN") # Used to determine whether to create a static or interface library

    set(PUBLIC_HEADERS ${TARGET_HEADERS})
    list(FILTER PUBLIC_HEADERS INCLUDE REGEX "^include/")
    set(PRIVATE_HEADERS ${TARGET_HEADERS})
    list(FILTER PRIVATE_HEADERS EXCLUDE REGEX "^include/")

    if(TARGET_SRC)
        message(STATUS "STATIC: ${TARGET}")
        set(LINKAGE "PUBLIC")
        add_library(${TARGET} STATIC ${TARGET_SRC})
        if(PRIVATE_HEADERS)
            target_sources(${TARGET} PRIVATE
                FILE_SET private_headers
                TYPE HEADERS
                BASE_DIRS
                    ${CMAKE_CURRENT_SOURCE_DIR}
                FILES
                    ${PRIVATE_HEADERS})
        endif()

        if(${VKB_WARNINGS_AS_ERRORS})
            if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang" OR "${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
                target_compile_options(${TARGET} PRIVATE -Werror)
                # target_compile_options(${TARGET} PRIVATE -Wall -Wextra -Wpedantic -Werror)
            elseif ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
                target_compile_options(${TARGET} PRIVATE /W3 /WX)
                # target_compile_options(${TARGET} PRIVATE /W4 /WX)
            endif()
        endif()
    else()
        message(STATUS "INTERFACE: ${TARGET}")
        set(LINKAGE "INTERFACE")
        add_library(${TARGET} INTERFACE)
        if(PRIVATE_HEADERS)
            message(FATAL_ERROR "Header-only component ${TARGET} can't have private headers: ${PRIVATE_HEADERS}")
        endif()
    endif()

    target_sources(${TARGET} ${LINKAGE}
        FILE_SET HEADERS
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}/include
        FILES
            ${PUBLIC_HEADERS})

    if (LINKAGE STREQUAL "UNKNOWN")
        message(FATAL_ERROR "Failed to determine linkage type for ${TARGET}")
    endif()

    if(TARGET_LINK_LIBS)
        target_link_libraries(${TARGET} ${LINKAGE} ${TARGET_LINK_LIBS})
    endif()

    target_compile_features(${TARGET} ${LINKAGE} cxx_std_17)

    set_property(TARGET ${TARGET} PROPERTY FOLDER ${TARGET_FOLDER})

    add_dependencies(vkb__components ${TARGET})
endfunction()
