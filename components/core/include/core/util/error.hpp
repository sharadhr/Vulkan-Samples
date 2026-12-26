/* Copyright (c) 2023-2026, Thomas Atkinson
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

#pragma once

#ifndef VKB_MODULE_PURVIEW
#	include "core/util/error_macros.hpp"

#	include <fmt/format.h>

#	include <stdexcept>
#	include <string>
#endif

#ifndef VKB_EXPORT
#	define VKB_EXPORT
#endif

VKB_EXPORT template <typename... Args>
inline void ERRORF(const std::string &format, Args &&...args)
{
	throw std::runtime_error(fmt::vformat(format, fmt::make_format_args(args...)));
}

VKB_EXPORT inline void ERRORF(const std::string &message)
{
	throw std::runtime_error(message);
}
