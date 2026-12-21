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
#include <ktx.h>
#include <vulkan/vulkan_hpp_macros.hpp>

#include "common/vkb_macros.h"
#include "core/util/error_macros.hpp"
#include "core/util/logging_macros.hpp"
#include "core/util/profiling_macros.hpp"

export module vkb.common;

import std.compat;
import fmt;
import glm;
import vulkan;
import vk_mem_alloc;
import vkb.core;
import vkb.filesystem;

// Re-export non-modular third-party symbols referenced in common's public API
export
{
	using ::ktxTexture;
	using ::ktxTexture1;
	using ::ktxTexture2;
}

#define VKB_MODULE_PURVIEW 1

export
{
#include "common/glm_common.h"
#include "common/helpers.h"
#include "common/hpp_strings.h"
#include "common/hpp_vk_common.h"
#include "common/ktx_common.h"
#include "common/optional.h"
#include "common/strings.h"
#include "common/tags.h"
#include "common/vertex.h"
#include "common/vk_common.h"
#include "common/vk_initializers.h"
#include "common/vulkan_exception.h"
#include "vulkan_type_mapping.h"
#include "structure_chain_builder.h"
#include "builder_base.h"
#include "geometry/frustum.h"
#include "camera.h"
#include "timer.h"
#include "heightmap.h"
#include "platform/input_events.h"
#include "platform/configuration.h"
#include "debug_info.h"
}

// clang-format on
