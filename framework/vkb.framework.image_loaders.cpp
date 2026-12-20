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
#include <volk.h>
#include <vk_mem_alloc.h>
#include <ktx.h>
#include <ktxvulkan.h>
#include <astcenc.h>

#include <stb_image.h>
#include <stb_image_resize.h>

#define TINYGLTF_NO_STB_IMAGE
#define TINYGLTF_NO_STB_IMAGE_WRITE
#define TINYGLTF_NO_EXTERNAL_IMAGE
#include <tiny_gltf.h>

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
import vkb.core;
import vkb.filesystem;

#define VKB_MODULE_PURVIEW 1
#include "scene_graph/components/image/astc.cpp"
#include "scene_graph/components/image/ktx.cpp"
#include "scene_graph/components/image/stb.cpp"
#include "scene_graph/components/image.cpp"
#include "scene_graph/components/hpp_image.cpp"
#include "gltf_loader.cpp"
