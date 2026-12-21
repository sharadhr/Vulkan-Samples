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
#include <volk.h>
#include <vk_mem_alloc.h>
#include <vulkan/vulkan_hpp_macros.hpp>

#include "common/vkb_macros.h"
#include "core/util/error_macros.hpp"
#include "core/util/logging_macros.hpp"
#include "core/util/profiling_macros.hpp"

module vkb.rendering;

import std.compat;
import fmt;
import glm;
import vulkan;
import vk_mem_alloc;
import vkb.core;
import vkb.filesystem;
import vkb.common;

#define VKB_MODULE_PURVIEW 1
#include "common/utils.cpp"
#include "fence_pool.cpp"
#include "semaphore_pool.cpp"
#include "resource_binding_state.cpp"
#include "resource_cache.cpp"
#include "hpp_resource_cache.cpp"
#include "resource_record.cpp"
#include "resource_replay.cpp"
#include "platform/window.cpp"
#include "rendering/postprocessing_pipeline.cpp"
#include "rendering/postprocessing_pass.cpp"
#include "rendering/postprocessing_renderpass.cpp"

// clang-format on
