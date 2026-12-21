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
#include "scene_graph/component.cpp"
#include "scene_graph/script.cpp"
#include "scene_graph/components/aabb.cpp"
#include "scene_graph/components/camera.cpp"
#include "scene_graph/components/perspective_camera.cpp"
#include "scene_graph/components/orthographic_camera.cpp"
#include "scene_graph/components/light.cpp"
#include "scene_graph/components/material.cpp"
#include "scene_graph/components/mesh.cpp"
#include "scene_graph/components/pbr_material.cpp"
#include "scene_graph/components/sub_mesh.cpp"
#include "scene_graph/components/texture.cpp"
#include "scene_graph/components/transform.cpp"
#include "scene_graph/scripts/free_camera.cpp"
#include "scene_graph/scripts/node_animation.cpp"
#include "scene_graph/scripts/animation.cpp"

// clang-format on
