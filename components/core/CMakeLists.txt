# Copyright (c) 2023-2025, Thomas Atkinson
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

vkb__register_component(
    NAME core
    HEADERS
        include/core/platform/context.hpp
        include/core/platform/entrypoint.hpp
        include/core/platform/entrypoint_macros.hpp

        include/core/util/strings.hpp
        include/core/util/error.hpp
        include/core/util/error_macros.hpp
        include/core/util/hash.hpp
        include/core/util/logging.hpp
        include/core/util/logging_macros.hpp
        include/core/util/profiling.hpp
        include/core/util/profiling_macros.hpp
    SRC
        src/strings.cpp
        src/logging.cpp
        src/profiling.cpp
    LINK_LIBS
        fmt::fmt
        $<$<BOOL:${VKB_PROFILING}>:TracyClient>
    PRIVATE_LINK_LIBS
        spdlog::spdlog
    CXX_MODULES
        vkb.core.cppm
    MODULE_SRC
        vkb.core.impl.cpp
    MODULE_PUBLIC_HEADERS
        include/core/platform/entrypoint_macros.hpp
        include/core/util/error_macros.hpp
        include/core/util/logging_macros.hpp
        include/core/util/profiling_macros.hpp
    MODULE_LINK_LIBS
        fmt-module
        $<$<BOOL:${VKB_PROFILING}>:TracyClient>
    MODULE_PRIVATE_LINK_LIBS
        spdlog-fmt-module
)

if(UNIX AND NOT ANDROID AND NOT APPLE)
    # Choose WSI based on VKB_WSI_SELECTION
    if (VKB_WSI_SELECTION STREQUAL XCB OR VKB_WSI_SELECTION STREQUAL XLIB OR VKB_WSI_SELECTION STREQUAL WAYLAND)
        find_package(PkgConfig REQUIRED)
    endif()
    if (VKB_WSI_SELECTION STREQUAL XCB)
        pkg_check_modules(XCB xcb REQUIRED)
    elseif (VKB_WSI_SELECTION STREQUAL XLIB)
        pkg_check_modules(X11 x11 REQUIRED)
    elseif (VKB_WSI_SELECTION STREQUAL WAYLAND)
        pkg_check_modules(WAYLAND wayland-client REQUIRED)
    elseif (VKB_WSI_SELECTION STREQUAL D2D)
        set(DIRECT_TO_DISPLAY TRUE)
        set(DIRECT_TO_DISPLAY TRUE PARENT_SCOPE)
    else()
        message(FATAL_ERROR "Unknown WSI")
    endif()
endif()

target_compile_definitions(vkb__core PUBLIC
    $<$<BOOL:${VKB_PROFILING}>:TRACY_ENABLE>
    $<$<PLATFORM_ID:Android>:VK_USE_PLATFORM_ANDROID_KHR>
    $<$<PLATFORM_ID:Android>:PLATFORM__ANDROID>
    $<$<PLATFORM_ID:Windows>:VK_USE_PLATFORM_WIN32_KHR>
    $<$<PLATFORM_ID:Windows>:PLATFORM__WINDOWS>
    $<$<PLATFORM_ID:Windows>:NOMINMAX>
    $<$<PLATFORM_ID:Darwin,iOS>:VK_USE_PLATFORM_METAL_EXT>
    $<$<PLATFORM_ID:Darwin,iOS>:PLATFORM__MACOS>
    $<$<PLATFORM_ID:Linux>:PLATFORM__LINUX>
    $<$<AND:$<PLATFORM_ID:Linux>,$<STREQUAL:${VKB_WSI_SELECTION},XCB>,$<BOOL:${XCB_FOUND}>>:VK_USE_PLATFORM_XCB_KHR>
    $<$<AND:$<PLATFORM_ID:Linux>,$<STREQUAL:${VKB_WSI_SELECTION},XLIB>,$<BOOL:${X11_FOUND}>>:VK_USE_PLATFORM_XLIB_KHR>
    $<$<AND:$<PLATFORM_ID:Linux>,$<STREQUAL:${VKB_WSI_SELECTION},WAYLAND>,$<BOOL:${WAYLAND_FOUND}>>:VK_USE_PLATFORM_WAYLAND_KHR>
    $<$<AND:$<PLATFORM_ID:Linux>,$<STREQUAL:${VKB_WSI_SELECTION},D2D>>:VK_USE_PLATFORM_DISPLAY_KHR>
    $<$<AND:$<PLATFORM_ID:Linux>,$<STREQUAL:${VKB_WSI_SELECTION},D2D>>:PLATFORM__LINUX_D2D>)