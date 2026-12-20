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
#	include <device/product_id.hpp>
#	include <game-activity/native_app_glue/android_native_app_glue.h>
#	include <hwcpipe/counter_database.hpp>
#	include <hwcpipe/gpu.hpp>
#	include <hwcpipe/sampler.hpp>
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
#include <ktx.h>
#include <spirv_glsl.hpp>

#define TINYGLTF_NO_STB_IMAGE
#define TINYGLTF_NO_STB_IMAGE_WRITE
#define TINYGLTF_NO_EXTERNAL_IMAGE
#include <tiny_gltf.h>

#include <imgui_macros.h>
#include <vulkan/vulkan_hpp_macros.hpp>

#include "common/vkb_macros.h"
#include "core/platform/entrypoint_macros.hpp"
#include "core/util/error_macros.hpp"
#include "core/util/logging_macros.hpp"
#include "core/util/profiling_macros.hpp"

export module vkb.framework;

import std.compat;
import fmt;
import glm;
import vulkan;
import vk_mem_alloc;
import imgui;
import vkb.core;
import vkb.filesystem;

// Re-export non-modular third-party symbols referenced in framework's public API
export
{
	using ::ktxTexture;
	using ::ktxTexture1;
	using ::ktxTexture2;
}

#define VKB_MODULE_PURVIEW 1

export
{
	// Common
#include "common/error.h"
#include "common/glm_common.h"
#include "common/helpers.h"
#include "common/hpp_error.h"
#include "common/hpp_vk_common.h"
#include "common/ktx_common.h"
#include "common/optional.h"
#include "common/strings.h"
#include "common/tags.h"
#include "common/vk_common.h"
#include "common/vk_initializers.h"

	// Core types and builders
#include "vulkan_type_mapping.h"
#include "structure_chain_builder.h"
#include "builder_base.h"
#include "core/vulkan_resource.h"
#include "core/debug.h"
#include "core/hpp_debug.h"
#include "core/instance.h"
#include "core/physical_device.h"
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

	// Geometry, scene graph, and loaders
#include "geometry/frustum.h"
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
#include "camera.h"
#include "timer.h"
#include "heightmap.h"
#include "gltf_loader.h"
#include "hpp_gltf_loader.h"

	// Resource management & rendering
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
#include "rendering/subpasses/geometry_subpass.h"
#include "rendering/subpasses/forward_subpass.h"
#include "rendering/subpasses/lighting_subpass.h"

	// Stats, GUI, platform, and sample base classes
#include "stats/stats_common.h"
#include "stats/stats_provider.h"
#include "stats/frame_time_stats_provider.h"
#include "stats/vulkan_stats_provider.h"
#if defined(PLATFORM__ANDROID)
#	include "stats/hwcpipe_stats_provider.h"
#endif
#include "stats/stats.h"
#include "debug_info.h"
#include "drawer.h"
#include "platform/input_events.h"
#include "platform/configuration.h"
#include "platform/window.h"
#include "platform/application.h"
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
#include "common/hpp_strings.h"
#include "core/hpp_query_pool.h"
#include "rendering/postprocessing_computepass.h"
#include "scene_graph/components/image/astc.h"
#include "scene_graph/components/image/ktx.h"
#include "scene_graph/components/image/stb.h"
#include "scene_graph/scripts/free_camera.h"
#include "scene_graph/scripts/node_animation.h"
#include "platform/headless_window.h"
#if defined(PLATFORM__ANDROID)
#	include "platform/android/android_window.h"
#elif defined(PLATFORM__LINUX_D2D)
#	include "platform/unix/direct_window.h"
#else
#	include "platform/glfw_window.h"
#endif
