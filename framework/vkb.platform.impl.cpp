/* Copyright (c) 2026, The Khronos Group
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 the "License";
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// clang-format off

module;

#include <cassert>
#include <cstdarg>

#if defined(PLATFORM__WINDOWS)
#	include <Windows.h>
#	include <shellapi.h>
#endif

#if defined(PLATFORM__ANDROID)
#	include <android/log.h>
#	include <game-activity/native_app_glue/android_native_app_glue.h>
#endif

#if defined(PLATFORM__LINUX_D2D)
#	include <termios.h>
#	include <unistd.h>
#endif

#include <volk.h>

#if !defined(PLATFORM__ANDROID) && !defined(PLATFORM__LINUX_D2D)
#	define GLFW_INCLUDE_NONE
#	include <GLFW/glfw3.h>
#	include <GLFW/glfw3native.h>
#endif

#include <imgui_macros.h>
#include <vulkan/vulkan_hpp_macros.hpp>

#include "common/vkb_macros.h"
#include "core/util/error_macros.hpp"
#include "core/util/logging_macros.hpp"
#include "core/util/profiling_macros.hpp"

module vkb.platform;

import std.compat;
import fmt;
import glm;
import vulkan;
import vk_mem_alloc;
import imgui;
import vkb.core;
import vkb.filesystem;
import vkb.common;
import vkb.rendering;
import vkb.stats;

#define VKB_MODULE_PURVIEW 1
#include "platform/headless_window.h"
#if defined(PLATFORM__ANDROID)
#	include "platform/android/android_window.h"
#elif defined(PLATFORM__LINUX_D2D)
#	include "platform/unix/direct_window.h"
#else
#	include "platform/glfw_window.h"
#endif
#include "drawer.cpp"
#include "platform/headless_window.cpp"
#include "platform/application.cpp"
#include "platform/platform.cpp"
#include "platform/plugins/plugin.cpp"

#if defined(PLATFORM__ANDROID)
#	include "platform/android/android_platform.cpp"
#	include "platform/android/android_window.cpp"
#elif defined(PLATFORM__LINUX_D2D)
#	include "platform/unix/unix_d2d_platform.cpp"
#	include "platform/unix/direct_window.cpp"
#else
#	include "platform/glfw_window.cpp"
#	if defined(PLATFORM__WINDOWS)
#		include "platform/windows/windows_platform.cpp"
#	else
#		include "platform/unix/unix_platform.cpp"
#	endif
#endif

// clang-format on
