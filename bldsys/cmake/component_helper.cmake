# Copyright (c) 2023-2026, Thomas Atkinson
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

if(VKB_BUILD_CXX_MODULES)
    add_custom_target(vkb__component_modules)
    set_target_properties(vkb__component_modules PROPERTIES FOLDER "CMake/CustomTargets")
endif()

# Create a new component
# Adds the component to the vkb__components target
# Automatically decides whether to create a static or interface library
# HEADERS under include/ form the component's public interface; any other headers are private to it
function(vkb__register_component)
    set(options)
    set(oneValueArgs
        NAME)
    set(multiValueArgs
        SRC
        HEADERS
        LINK_LIBS
        PRIVATE_LINK_LIBS
        CXX_MODULES
        MODULE_SRC
        MODULE_PUBLIC_HEADERS
        MODULE_LINK_LIBS
        MODULE_PRIVATE_LINK_LIBS)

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
        add_library(${TARGET} STATIC)
        target_sources(${TARGET} PRIVATE ${TARGET_SRC})
        if(PRIVATE_HEADERS)
            target_sources(${TARGET} PRIVATE
                FILE_SET private_headers
                TYPE HEADERS
                BASE_DIRS
                    ${CMAKE_CURRENT_SOURCE_DIR}
                FILES
                    ${PRIVATE_HEADERS})
        endif()

        target_compile_options(${TARGET} PRIVATE
            $<$<AND:$<BOOL:${VKB_WARNINGS_AS_ERRORS}>,$<CXX_COMPILER_ID:Clang,GNU>>:-Werror>
            $<$<AND:$<BOOL:${VKB_WARNINGS_AS_ERRORS}>,$<CXX_COMPILER_ID:MSVC>>:/W3>
            $<$<AND:$<BOOL:${VKB_WARNINGS_AS_ERRORS}>,$<CXX_COMPILER_ID:MSVC>>:/WX>)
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

    if(TARGET_PRIVATE_LINK_LIBS)
        target_link_libraries(${TARGET} PRIVATE ${TARGET_PRIVATE_LINK_LIBS})
    endif()

    target_compile_features(${TARGET} ${LINKAGE} cxx_std_20)

    set_property(TARGET ${TARGET} PROPERTY FOLDER ${TARGET_FOLDER})

    add_dependencies(vkb__components ${TARGET})

    if(VKB_BUILD_CXX_MODULES AND (TARGET_CXX_MODULES OR TARGET_MODULE_SRC))
        set(MODULE_TARGET "${TARGET}_module")
        message(STATUS "MODULE: ${MODULE_TARGET}")
        add_library(${MODULE_TARGET} STATIC)
        if(TARGET_MODULE_SRC)
            target_sources(${MODULE_TARGET} PRIVATE ${TARGET_MODULE_SRC})
        endif()
        if(TARGET_CXX_MODULES)
            target_sources(${MODULE_TARGET}
                PUBLIC
                    FILE_SET CXX_MODULES
                    BASE_DIRS
                        ${CMAKE_CURRENT_SOURCE_DIR}
                    FILES
                        ${TARGET_CXX_MODULES})
        endif()
        if(TARGET_MODULE_PUBLIC_HEADERS)
            target_sources(${MODULE_TARGET}
                PUBLIC
                    FILE_SET HEADERS
                    BASE_DIRS
                        ${CMAKE_CURRENT_SOURCE_DIR}/include
                    FILES
                        ${TARGET_MODULE_PUBLIC_HEADERS})
        endif()
        set(MODULE_PURVIEW_HEADERS ${PUBLIC_HEADERS})
        if(TARGET_MODULE_PUBLIC_HEADERS)
            list(REMOVE_ITEM MODULE_PURVIEW_HEADERS ${TARGET_MODULE_PUBLIC_HEADERS})
        endif()
        if(MODULE_PURVIEW_HEADERS)
            target_sources(${MODULE_TARGET}
                PRIVATE
                    FILE_SET module_purview_headers
                    TYPE HEADERS
                    BASE_DIRS
                        ${CMAKE_CURRENT_SOURCE_DIR}/include
                    FILES
                        ${MODULE_PURVIEW_HEADERS})
        endif()
        if(PRIVATE_HEADERS)
            target_sources(${MODULE_TARGET}
                PRIVATE
                    FILE_SET private_headers
                    TYPE HEADERS
                    BASE_DIRS
                        ${CMAKE_CURRENT_SOURCE_DIR}
                    FILES
                        ${PRIVATE_HEADERS})
        endif()
        target_compile_definitions(${MODULE_TARGET} PUBLIC
            VKB_USE_CXX_MODULES
            $<TARGET_PROPERTY:${TARGET},INTERFACE_COMPILE_DEFINITIONS>)
        target_compile_options(${MODULE_TARGET}
            PUBLIC
                ${VKB_MODULE_PUBLIC_OPTIONS}
            PRIVATE
                $<$<AND:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>>:-Wno-unused-command-line-argument>)
        if(TARGET_MODULE_LINK_LIBS)
            target_link_libraries(${MODULE_TARGET} PUBLIC
                ${TARGET_MODULE_LINK_LIBS})
        endif()
        if(TARGET_MODULE_PRIVATE_LINK_LIBS)
            target_link_libraries(${MODULE_TARGET} PRIVATE
                ${TARGET_MODULE_PRIVATE_LINK_LIBS})
        endif()
        target_compile_features(${MODULE_TARGET} PUBLIC cxx_std_20)
        set_target_properties(${MODULE_TARGET} PROPERTIES
            CXX_SCAN_FOR_MODULES ON
            POSITION_INDEPENDENT_CODE ON
            FOLDER "${TARGET_FOLDER}/Modules")
        add_dependencies(vkb__component_modules ${MODULE_TARGET})
    endif()
endfunction()
