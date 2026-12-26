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
#define VMA_VULKAN_HEADERS_ALREADY_INCLUDED 1
#include <vk_mem_alloc.h>
#include <ktx.h>
#include <spirv_glsl.hpp>
#include <vulkan/vulkan_hpp_macros.hpp>

#include "common/vkb_macros.h"
#include "core/util/error_macros.hpp"
#include "core/util/logging_macros.hpp"
#include "core/util/profiling_macros.hpp"

export module vkb.rendering;

import std.compat;
import fmt;
import glm;
import vulkan;
import vk_mem_alloc;
import vkb.core;
import vkb.filesystem;
import vkb.common;

// Re-export C VMA types, enums, and functions used by C-API samples and downstream modules
export
{
	using ::VmaAllocation;
	using ::VmaAllocationCreateFlagBits;
	using ::VmaAllocationCreateFlags;
	using ::VmaAllocationCreateInfo;
	using ::VmaAllocationInfo;
	using ::VmaAllocator;
	using ::VmaAllocatorCreateInfo;
	using ::VmaMemoryUsage;
	using ::VmaPool;
	using ::VmaVulkanFunctions;
	using ::VMA_ALLOCATION_CREATE_CAN_ALIAS_BIT;
	using ::VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
	using ::VMA_ALLOCATION_CREATE_DONT_BIND_BIT;
	using ::VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT;
	using ::VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
	using ::VMA_ALLOCATION_CREATE_MAPPED_BIT;
	using ::VMA_MEMORY_USAGE_AUTO;
	using ::VMA_MEMORY_USAGE_CPU_ONLY;
	using ::VMA_MEMORY_USAGE_CPU_TO_GPU;
	using ::VMA_MEMORY_USAGE_GPU_ONLY;
	using ::VMA_MEMORY_USAGE_GPU_TO_CPU;
	using ::VMA_MEMORY_USAGE_UNKNOWN;
	using ::vmaAllocateMemory;
	using ::vmaCreateAllocator;
	using ::vmaCreateBuffer;
	using ::vmaCreateImage;
	using ::vmaDestroyAllocator;
	using ::vmaDestroyBuffer;
	using ::vmaDestroyImage;
	using ::vmaFreeMemory;
}

#define VKB_MODULE_PURVIEW 1

export
{
	// Core Vulkan wrappers
#include "core/vulkan_resource.h"
#include "core/debug.h"
#include "core/hpp_debug.h"
#include "core/instance.h"
#include "core/physical_device.h"
#include "builder_base.h"
#include "core/allocated.h"
#include "core/buffer.h"
#include "core/image.h"
#include "core/image_view.h"
#include "core/hpp_image.h"
#include "core/hpp_image_view.h"
#include "core/sampler.h"
#include "core/hpp_sampler.h"
#include "core/sampled_image.h"
#include "core/shader_module.h"
#include "spirv_reflection.h"
#include "core/descriptor_set_layout.h"
#include "core/descriptor_pool.h"
#include "core/descriptor_set.h"
#include "core/hpp_descriptor_set_layout.h"
#include "core/hpp_descriptor_pool.h"
#include "core/hpp_descriptor_set.h"
#include "core/pipeline_layout.h"
#include "core/hpp_pipeline_layout.h"
#include "core/render_pass.h"
#include "core/hpp_render_pass.h"
#include "core/framebuffer.h"
#include "core/hpp_framebuffer.h"
#include "core/pipeline.h"
#include "core/hpp_pipeline.h"
#include "core/queue.h"
#include "core/hpp_queue.h"
#include "core/swapchain.h"
#include "core/hpp_swapchain.h"
#include "core/query_pool.h"
#include "core/acceleration_structure.h"
#include "core/command_pool_base.h"

namespace vkb
{
class HPPResourceRecord;
namespace core
{
template <vkb::BindingType bindingType>
class Device;
using DeviceCpp = Device<vkb::BindingType::Cpp>;
}        // namespace core
}        // namespace vkb
}

namespace vkb::common
{
template <class T, class... A>
T &request_resource(vkb::core::DeviceCpp          &device,
                    vkb::HPPResourceRecord        *recorder,
                    std::unordered_map<size_t, T> &resources,
                    A &...args);
}        // namespace vkb::common

export
{
#include "core/device.h"
#include "core/command_pool.h"
#include "core/command_buffer.h"

	// Scene graph core
#include "scene_graph/component.h"
#include "scene_graph/components/transform.h"
#include "scene_graph/node.h"
#include "scene_graph/script.h"
#include "scene_graph/scene.h"
#include "scene_graph/components/aabb.h"
#include "scene_graph/components/camera.h"
#include "scene_graph/components/perspective_camera.h"
#include "scene_graph/components/orthographic_camera.h"
#include "scene_graph/components/image.h"
#include "scene_graph/components/hpp_image.h"
#include "scene_graph/components/image/astc.h"
#include "scene_graph/components/light.h"
#include "scene_graph/components/material.h"
#include "scene_graph/components/pbr_material.h"
#include "scene_graph/components/hpp_material.h"
#include "scene_graph/components/sampler.h"
#include "scene_graph/components/texture.h"
#include "scene_graph/components/hpp_texture.h"
#include "scene_graph/components/sub_mesh.h"
#include "scene_graph/components/hpp_sub_mesh.h"
#include "scene_graph/components/mesh.h"
#include "scene_graph/components/hpp_mesh.h"
#include "scene_graph/scripts/animation.h"

	// Resource management & core rendering
#include "buffer_pool.h"
#include "fence_pool.h"
#include "hpp_fence_pool.h"
#include "semaphore_pool.h"
#include "hpp_semaphore_pool.h"
#include "resource_binding_state.h"
#include "hpp_resource_binding_state.h"
#include "resource_record.h"
#include "hpp_resource_record.h"
}

// Internal resource caching helpers (unexported — detail namespaces must not be exported or leaked)
#include "common/resource_caching.h"
#include "common/hpp_resource_caching.h"

export
{
#include "resource_cache.h"
#include "hpp_resource_cache.h"
#include "resource_replay.h"
#include "hpp_resource_replay.h"
#include "platform/window.h"
#include "rendering/pipeline_state.h"
#include "rendering/render_target.h"
#include "rendering/render_frame.h"
#include "rendering/render_context.h"
#include "common/utils.h"
#include "common/hpp_utils.h"
#include "rendering/subpass.h"
#include "rendering/render_pipeline.h"
#include "rendering/postprocessing_pass.h"
#include "rendering/postprocessing_renderpass.h"
#include "rendering/postprocessing_pipeline.h"
}

// Private implementation headers (not exported)
#include "core/hpp_query_pool.h"
#include "scene_graph/components/image/ktx.h"
#include "scene_graph/components/image/stb.h"
#include "scene_graph/scripts/free_camera.h"
#include "scene_graph/scripts/node_animation.h"

// clang-format on
