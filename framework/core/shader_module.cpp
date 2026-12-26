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

#ifndef VKB_MODULE_PURVIEW
#	include "core/shader_module.h"
#	include "spirv_reflection.h"
#endif

namespace vkb
{
namespace core
{
bool reflect_shader_resources(vk::ShaderStageFlagBits                    stage,
                              std::vector<uint32_t> const               &spirv,
                              std::vector<vkb::core::ShaderResourceCpp> &resources,
                              vkb::core::ShaderVariant const            &variant)
{
	SPIRVReflectionCpp spirv_reflection;
	return spirv_reflection.reflect_shader_resources(stage, spirv, resources, variant);
}
}        // namespace core
}        // namespace vkb
