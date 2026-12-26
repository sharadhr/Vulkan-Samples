/* Copyright (c) 2024-2026, Thomas Atkinson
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
#	include <memory>
#	include <string>
#	include <string_view>
#	include <utility>
#	include <vector>

#	include <spdlog/cfg/env.h>
#	include <spdlog/sinks/basic_file_sink.h>
#	include <spdlog/spdlog.h>

#	ifdef PLATFORM__ANDROID
#		include <spdlog/sinks/android_sink.h>
#	else
#		include <spdlog/sinks/stdout_color_sinks.h>
#	endif

#	include "core/util/logging.hpp"
#endif

namespace vkb
{
namespace logging
{
namespace
{
spdlog::level::level_enum to_spdlog_level(Level level)
{
	switch (level)
	{
		case Level::Trace:
			return spdlog::level::trace;
		case Level::Debug:
			return spdlog::level::debug;
		case Level::Info:
			return spdlog::level::info;
		case Level::Warn:
			return spdlog::level::warn;
		case Level::Error:
			return spdlog::level::err;
		default:
			return spdlog::level::info;
	}
}
}        // namespace

void init()
{
	// Taken from "spdlog/cfg/env.h" and renamed SPDLOG_LEVEL to VKB_LOG_LEVEL
	auto env_val = spdlog::details::os::getenv("VKB_LOG_LEVEL");
	if (!env_val.empty())
	{
		spdlog::cfg::helpers::load_levels(env_val);
	}

#ifdef PLATFORM__ANDROID
	auto logger = spdlog::android_logger_mt("vkb", "VulkanSamples");
#else
	auto logger = spdlog::stdout_color_mt("vkb");
#endif

	logger->set_pattern(LOGGER_FORMAT);
	logger->set_level(spdlog::level::trace);
	spdlog::set_default_logger(logger);
}

void init_default(Level level, std::string_view pattern)
{
	std::vector<spdlog::sink_ptr> sinks;
#ifdef PLATFORM__ANDROID
	sinks.push_back(std::make_shared<spdlog::sinks::android_sink_mt>(PROJECT_NAME));
#else
	sinks.push_back(std::make_shared<spdlog::sinks::stdout_color_sink_mt>());
#endif

	auto logger = std::make_shared<spdlog::logger>("logger", sinks.begin(), sinks.end());
	logger->set_level(to_spdlog_level(level));
	logger->set_pattern(std::string(pattern));
	spdlog::set_default_logger(std::move(logger));
}

void add_file_sink(const std::string &filename, bool truncate)
{
	auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(filename, truncate);
	sink->set_pattern(LOGGER_FORMAT);
	spdlog::default_logger()->sinks().push_back(std::move(sink));
}

void shutdown()
{
	spdlog::drop_all();
}

void log(Level level, std::string_view message)
{
	spdlog::default_logger_raw()->log(to_spdlog_level(level), spdlog::string_view_t{message.data(), message.size()});
}
}        // namespace logging
}        // namespace vkb