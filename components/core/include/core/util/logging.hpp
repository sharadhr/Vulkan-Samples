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

#include <fmt/format.h>

#include <string>
#include <string_view>
#include <utility>

#define LOGGER_FORMAT "[%^%l%$] %v"
#define PROJECT_NAME "VulkanSamples"

#define LOGI(...) vkb::logging::info(__VA_ARGS__);
#define LOGW(...) vkb::logging::warn(__VA_ARGS__);
#define LOGE(...) vkb::logging::error(__VA_ARGS__);
#define LOGD(...) vkb::logging::debug(__VA_ARGS__);

namespace vkb
{
namespace logging
{
enum class Level
{
	Trace,
	Debug,
	Info,
	Warn,
	Error,
};

void init();
void init_default(Level level, std::string_view pattern = LOGGER_FORMAT);
void add_file_sink(const std::string &filename, bool truncate = true);
void shutdown();

void log(Level level, std::string_view message);

inline void info(std::string_view message)
{
	log(Level::Info, message);
}

inline void warn(std::string_view message)
{
	log(Level::Warn, message);
}

inline void error(std::string_view message)
{
	log(Level::Error, message);
}

inline void debug(std::string_view message)
{
	log(Level::Debug, message);
}

template <typename... Args>
    requires(sizeof...(Args) > 0)
inline void info(fmt::format_string<Args...> fmt_str, Args &&...args)
{
	log(Level::Info, fmt::format(fmt_str, std::forward<Args>(args)...));
}

template <typename... Args>
    requires(sizeof...(Args) > 0)
inline void warn(fmt::format_string<Args...> fmt_str, Args &&...args)
{
	log(Level::Warn, fmt::format(fmt_str, std::forward<Args>(args)...));
}

template <typename... Args>
    requires(sizeof...(Args) > 0)
inline void error(fmt::format_string<Args...> fmt_str, Args &&...args)
{
	log(Level::Error, fmt::format(fmt_str, std::forward<Args>(args)...));
}

template <typename... Args>
    requires(sizeof...(Args) > 0)
inline void debug(fmt::format_string<Args...> fmt_str, Args &&...args)
{
	log(Level::Debug, fmt::format(fmt_str, std::forward<Args>(args)...));
}
}        // namespace logging
}        // namespace vkb