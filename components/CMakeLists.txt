# Copyright (c) 2023-2024, Thomas Atkinson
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

add_subdirectory(core)

if(ANDROID)
    add_subdirectory(android)
elseif(WIN32)
    add_subdirectory(windows)
elseif(APPLE OR UNIX)
if(IOS)
    add_subdirectory(ios)
else ()
    add_subdirectory(unix)
endif ()
else()
    message(FATAL_ERROR "Unsupported platform")
endif()


add_subdirectory(filesystem)

target_link_libraries(vkb__core INTERFACE
    $<TARGET_NAME_IF_EXISTS:vkb__android_platform>
    $<TARGET_NAME_IF_EXISTS:vkb__windows_platform>
    $<TARGET_NAME_IF_EXISTS:vkb__ios_platform>
    $<TARGET_NAME_IF_EXISTS:vkb__unix_platform>)

if(TARGET vkb__core_module)
    target_link_libraries(vkb__core_module INTERFACE
        $<TARGET_NAME_IF_EXISTS:vkb__android_platform_module>
        $<TARGET_NAME_IF_EXISTS:vkb__windows_platform_module>
        $<TARGET_NAME_IF_EXISTS:vkb__unix_platform_module>)
endif()