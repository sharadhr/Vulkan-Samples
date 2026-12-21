#[[
 Copyright (c) 2019-2026, Arm Limited and Contributors

 SPDX-License-Identifier: Apache-2.0

 Licensed under the Apache License, Version 2.0 the "License";
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

     http://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.

 ]]

cmake_minimum_required(VERSION 3.28...4.5)

# Snake case to Pascal case helper

function(snake_case_to_pascal_case SNAKE PASCAL)
    set(SNAKE_CASE ${SNAKE})
    string(LENGTH "${SNAKE_CASE}" LEN)
    string(REGEX MATCH "(^.)" FIRST_LETTER "${SNAKE_CASE}")
    string(TOUPPER "${FIRST_LETTER}" FIRST_LETTER)
    string(SUBSTRING "${SNAKE_CASE}" 1 ${LEN} REST)
    set(SNAKE_CASE "${FIRST_LETTER}${REST}")

    string(REGEX MATCH "_([a-zA-Z])[^_]+" HAS_UNDER_SCORES "${SNAKE_CASE}")
    if(HAS_UNDER_SCORES)
        while(true)
            string(REGEX MATCH "_([a-zA-Z])" NEXT "${SNAKE_CASE}")

            if(NEXT)
                string(SUBSTRING "${NEXT}" 1 1 FIRST_LETTER)
                string(TOUPPER "${FIRST_LETTER}" FIRST_LETTER)
                string(REGEX REPLACE "${NEXT}" "${FIRST_LETTER}" SNAKE_CASE "${SNAKE_CASE}")
            else()
                break()
            endif()

        endwhile()
    endif()

    set(${PASCAL} ${SNAKE_CASE} PARENT_SCOPE)
endfunction()

# Plugins
file(GLOB PLUGINS_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*")

set(PLUGINS)
foreach(DIR IN LISTS PLUGINS_FILES)
    if (IS_DIRECTORY ${DIR})
        string(REPLACE "${CMAKE_CURRENT_SOURCE_DIR}/" "" PLUGIN ${DIR})
        list(APPEND PLUGINS "${PLUGIN}")
    endif()
endforeach()

# filter compiled plugins
if(NOT ${VKB_BUILD_TESTS})
    list(REMOVE_ITEM PLUGINS "start_test")
endif()

# Generate plugins.cpp

set(PLUGINS_MODULE_PREAMBLE [[#include "plugins.h"

#include <memory>]])
set(PLUGIN_INCLUDE_FILES)
set(INIT_PLUGINS)

foreach(EXT_SNAKE IN LISTS PLUGINS)
    message("-- Plugin `${EXT_SNAKE}` - BUILD")
    snake_case_to_pascal_case("${EXT_SNAKE}" EXT_PASCAL)

    list(APPEND PLUGIN_INCLUDE_FILES "#include \"${EXT_SNAKE}/${EXT_SNAKE}.h\"")
    list(APPEND INIT_PLUGINS "\t\tADD_PLUGIN(${EXT_PASCAL})")
endforeach()

list(JOIN PLUGIN_INCLUDE_FILES "\n" PLUGIN_INCLUDE_FILES)
list(JOIN INIT_PLUGINS ";\n" INIT_PLUGINS)
set(INIT_PLUGINS "${INIT_PLUGINS};")

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/plugins.cpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/plugins.cpp)

# Create plugins library

set(PLUGIN_CPP_FILES)

# plugins.h, and the plugin headers included by samples, are public
set(PUBLIC_HEADERS
    plugins.h
)
set(PRIVATE_HEADERS)

foreach(PLUGIN IN LISTS PLUGINS)
    if(PLUGIN STREQUAL "benchmark_mode")
        list(APPEND PUBLIC_HEADERS "${PLUGIN}/${PLUGIN}.h")
    else()
        list(APPEND PRIVATE_HEADERS "${PLUGIN}/${PLUGIN}.h")
    endif()
    list(APPEND PLUGIN_CPP_FILES "${PLUGIN}/${PLUGIN}.cpp")
endforeach()

add_library(plugins STATIC
    ${CMAKE_CURRENT_BINARY_DIR}/plugins.cpp
    ${PLUGIN_CPP_FILES})
set_target_properties(plugins PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    CXX_SCAN_FOR_MODULES OFF)
target_sources(plugins
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            ${PUBLIC_HEADERS}
    PRIVATE
        FILE_SET private_headers
        TYPE HEADERS
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            ${PRIVATE_HEADERS})
target_link_libraries(plugins PUBLIC framework)
set_target_properties(plugins PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    FOLDER "components")
if(VKB_USE_PCH AND NOT VKB_BUILD_CXX_MODULES)
    target_precompile_headers(plugins REUSE_FROM framework)
endif()

if(VKB_BUILD_CXX_MODULES)
    set(PLUGIN_PUBLIC_PARTITIONS)
    set(PLUGIN_INTERNAL_PARTITIONS)
    set(PLUGIN_INCLUDE_FILES)

    foreach(PLUGIN IN LISTS PLUGINS)
        if(PLUGIN STREQUAL "benchmark_mode")
            list(APPEND PLUGIN_PUBLIC_PARTITIONS "${PLUGIN}/${PLUGIN}.cppm")
        else()
            list(APPEND PLUGIN_INTERNAL_PARTITIONS "${PLUGIN}/${PLUGIN}.cppm")
            list(APPEND PLUGIN_INCLUDE_FILES "import :${PLUGIN}")
        endif()
    endforeach()

    list(JOIN PLUGIN_INCLUDE_FILES ";\n" PLUGIN_INCLUDE_FILES)
    if(PLUGIN_INCLUDE_FILES)
        set(PLUGIN_INCLUDE_FILES "${PLUGIN_INCLUDE_FILES};")
    endif()
    set(PLUGINS_MODULE_PREAMBLE [[module;

#include "common/vkb_module_prelude.h"

module vkb.plugins;

import std.compat;
import vkb.framework;]])

    set(PLUGIN_REGISTRY_FILE "${CMAKE_CURRENT_BINARY_DIR}/vkb.plugins.registry.cpp")
    configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/plugins.cpp.in
        ${PLUGIN_REGISTRY_FILE})

    add_library(plugins_module STATIC
        vkb.plugins.impl.cpp
        ${PLUGIN_REGISTRY_FILE})
    target_sources(plugins_module
        PUBLIC
            FILE_SET CXX_MODULES
            BASE_DIRS
                ${CMAKE_CURRENT_SOURCE_DIR}
            FILES
                vkb.plugins.cppm
                ${PLUGIN_PUBLIC_PARTITIONS}
        PRIVATE
            FILE_SET internal_partitions
            TYPE CXX_MODULES
            BASE_DIRS
                ${CMAKE_CURRENT_SOURCE_DIR}
            FILES
                ${PLUGIN_INTERNAL_PARTITIONS}
        PRIVATE
            FILE_SET plugin_sources
            TYPE HEADERS
            BASE_DIRS
                ${CMAKE_CURRENT_SOURCE_DIR}
            FILES
                ${PUBLIC_HEADERS}
                ${PRIVATE_HEADERS})
    target_compile_definitions(plugins_module PRIVATE
        $<$<BOOL:${VKB_BUILD_TESTS}>:VKB_BUILD_TESTS>)
    target_include_directories(plugins_module PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR})
    target_compile_options(plugins_module
        PUBLIC
            ${VKB_MODULE_PUBLIC_OPTIONS}
        PRIVATE
            $<$<AND:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>>:-Wno-unused-command-line-argument>)
    target_link_libraries(plugins_module PUBLIC framework_module)
    target_compile_features(plugins_module PUBLIC cxx_std_20)
    set_target_properties(plugins_module PROPERTIES
        CXX_SCAN_FOR_MODULES ON
        POSITION_INDEPENDENT_CODE ON
        FOLDER "Plugins/Modules")
endif()
