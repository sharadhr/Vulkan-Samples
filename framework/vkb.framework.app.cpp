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

module;

#include <cassert>
#include <cstdarg>
#include <ktx.h>
#include <volk.h>
#include <vk_mem_alloc.h>

#if defined(PLATFORM__ANDROID)
#	include <device/product_id.hpp>
#	include <hwcpipe/counter_database.hpp>
#	include <hwcpipe/gpu.hpp>
#	include <hwcpipe/sampler.hpp>
#	include <unistd.h>
#endif

#include <imgui_macros.h>
#include <vulkan/vulkan_hpp_macros.hpp>

#include "common/vkb_macros.h"
#include "core/util/error_macros.hpp"
#include "core/util/logging_macros.hpp"
#include "core/util/profiling_macros.hpp"

module vkb.framework;

import std.compat;
import fmt;
import glm;
import vulkan;
import vk_mem_alloc;
import imgui;
import vkb.core;
import vkb.filesystem;

#define VKB_MODULE_PURVIEW 1
#include "drawer.cpp"
#include "debug_info.cpp"
#include "fence_pool.cpp"
#include "heightmap.cpp"
#include "semaphore_pool.cpp"
#include "resource_binding_state.cpp"
#include "resource_cache.cpp"
#include "resource_record.cpp"
#include "resource_replay.cpp"
#include "api_vulkan_sample.cpp"
#include "timer.cpp"
#include "camera_core.cpp"
#include "hpp_api_vulkan_sample.cpp"
#include "hpp_resource_cache.cpp"
#include "stats/stats_provider.cpp"
#include "stats/frame_time_stats_provider.cpp"
#include "stats/vulkan_stats_provider.cpp"
#if defined(PLATFORM__ANDROID)
#	include "stats/hwcpipe_stats_provider.cpp"
#endif
