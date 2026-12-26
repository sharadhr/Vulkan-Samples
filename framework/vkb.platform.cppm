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
#include <sys/stat.h>

#if defined(_WIN32)
#	include <ShellScalingAPI.h>
#	include <fcntl.h>
#	include <io.h>
#	include <windows.h>
#endif

#if defined(PLATFORM__MACOS)
#	include <TargetConditionals.h>
#endif

#if defined(PLATFORM__ANDROID)
#	include <game-activity/native_app_glue/android_native_app_glue.h>
#	include <unistd.h>
#endif

#if defined(PLATFORM__LINUX_D2D)
#	include <termios.h>
#	include <unistd.h>
#endif

#if !defined(PLATFORM__ANDROID) && !defined(PLATFORM__LINUX_D2D)
#	define GLFW_INCLUDE_NONE
#	include <GLFW/glfw3.h>
#endif

#include <volk.h>
#include <vk_mem_alloc.h>
#include <imgui_macros.h>
#include <vulkan/vulkan_hpp_macros.hpp>

#include "common/vkb_macros.h"
#include "core/platform/entrypoint_macros.hpp"
#include "core/util/error_macros.hpp"
#include "core/util/logging_macros.hpp"
#include "core/util/profiling_macros.hpp"

export module vkb.platform;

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
import vkb.scene;
import vkb.stats;

#define VKB_MODULE_PURVIEW 1

export
{
#include "drawer.h"
#include "platform/application.h"
#include "platform/app_info.h"
#include "apps.h"
#include "gui.h"
#include "platform/plugins/plugin.h"
#include "platform/plugins/plugin_base.h"
#include "platform/platform.h"
#if defined(PLATFORM__WINDOWS)
#	include "platform/windows/windows_platform.h"
#elif defined(PLATFORM__ANDROID)
#	include "platform/android/android_platform.h"
#elif defined(PLATFORM__LINUX_D2D)
#	include "platform/unix/unix_d2d_platform.h"
#elif defined(PLATFORM__LINUX) || defined(PLATFORM__MACOS)
#	include "platform/unix/unix_platform.h"
#endif
#include "vulkan_sample.h"
#include "api_vulkan_sample.h"
#include "hpp_api_vulkan_sample.h"
}

// Private implementation headers (not exported)
#include "platform/headless_window.h"
#if defined(PLATFORM__ANDROID)
#	include "platform/android/android_window.h"
#elif defined(PLATFORM__LINUX_D2D)
#	include "platform/unix/direct_window.h"
#else
#	include "platform/glfw_window.h"
#endif

// clang-format on
