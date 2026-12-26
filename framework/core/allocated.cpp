/* Copyright (c) 2021-2026, NVIDIA CORPORATION. All rights reserved.
 * Copyright (c) 2024-2026, Bradley Austin Davis. All rights reserved.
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
#	include "allocated.h"
#endif

namespace vkb
{

namespace allocated
{

vma::Allocator &get_memory_allocator()
{
	static vma::Allocator memory_allocator{};
	return memory_allocator;
}

void init(const vma::AllocatorCreateInfo &create_info)
{
	auto &allocator = get_memory_allocator();
	if (!allocator)
	{
		vk::Result result = vma::createAllocator(&create_info, &allocator);
		if (result != vk::Result::eSuccess)
		{
			throw vkb::common::VulkanExceptionC{static_cast<VkResult>(result), "Cannot create allocator"};
		}
	}
}

void shutdown()
{
	auto &allocator = get_memory_allocator();
	if (allocator)
	{
		vma::TotalStatistics stats = allocator.calculateStatistics();
		LOGI("Total device memory leaked: {} bytes.", stats.total.statistics.allocationBytes);
		allocator.destroy();
		allocator = nullptr;
	}
}

}        // namespace allocated
}        // namespace vkb
