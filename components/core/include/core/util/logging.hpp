/* Copyright (c) 2018-2024, Arm Limited and Contributors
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
#	include "core/util/logging_macros.hpp"

#	include <fmt/format.h>

#	include <string>
#	include <string_view>
#	include <utility>
#endif

#ifndef VKB_EXPORT
#	define VKB_EXPORT
#endif

namespace vkb
{
namespace logging
{
VKB_EXPORT enum class Level
{
	Trace,
	Debug,
	Info,
	Warn,
	Error,
};

VKB_EXPORT void init();
VKB_EXPORT void init_default(Level level, std::string_view pattern = LOGGER_FORMAT);
VKB_EXPORT void add_file_sink(const std::string &filename, bool truncate = true);
VKB_EXPORT void shutdown();

VKB_EXPORT void log(Level level, std::string_view message);

VKB_EXPORT inline void info(std::string_view message)
{
	log(Level::Info, message);
}

VKB_EXPORT inline void warn(std::string_view message)
{
	log(Level::Warn, message);
}

VKB_EXPORT inline void error(std::string_view message)
{
	log(Level::Error, message);
}

VKB_EXPORT inline void debug(std::string_view message)
{
	log(Level::Debug, message);
}

VKB_EXPORT template <typename... Args>
    requires(sizeof...(Args) > 0)
inline void info(fmt::format_string<Args...> fmt_str, Args &&...args)
{
	log(Level::Info, fmt::format(fmt_str, std::forward<Args>(args)...));
}

VKB_EXPORT template <typename... Args>
    requires(sizeof...(Args) > 0)
inline void warn(fmt::format_string<Args...> fmt_str, Args &&...args)
{
	log(Level::Warn, fmt::format(fmt_str, std::forward<Args>(args)...));
}

VKB_EXPORT template <typename... Args>
    requires(sizeof...(Args) > 0)
inline void error(fmt::format_string<Args...> fmt_str, Args &&...args)
{
	log(Level::Error, fmt::format(fmt_str, std::forward<Args>(args)...));
}

VKB_EXPORT template <typename... Args>
    requires(sizeof...(Args) > 0)
inline void debug(fmt::format_string<Args...> fmt_str, Args &&...args)
{
	log(Level::Debug, fmt::format(fmt_str, std::forward<Args>(args)...));
}
}        // namespace logging
}        // namespace vkb