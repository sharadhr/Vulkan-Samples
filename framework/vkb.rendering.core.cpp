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
#include <spirv_glsl.hpp>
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
#include "spirv_reflection.h"
#include "core/shader_module.cpp"
#include "core/command_pool_base.cpp"
#include "core/debug.cpp"
#include "core/image_core.cpp"
#include "core/pipeline_layout.cpp"
#include "core/pipeline.cpp"
#include "core/descriptor_set_layout.cpp"
#include "core/descriptor_pool.cpp"
#include "core/descriptor_set.cpp"
#include "core/queue.cpp"
#include "core/swapchain.cpp"
#include "core/allocated.cpp"
#include "core/image_view.cpp"
#include "core/sampled_image.cpp"
#include "core/sampler_core.cpp"
#include "core/framebuffer.cpp"
#include "core/render_pass.cpp"
#include "core/query_pool.cpp"
#include "core/acceleration_structure.cpp"

// clang-format on
