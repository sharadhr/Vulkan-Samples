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

#include <cstdlib>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <spdlog/cfg/env.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/spdlog.h>

#ifdef PLATFORM__ANDROID
#	include <spdlog/sinks/android_sink.h>
#else
#	include <spdlog/sinks/stdout_color_sinks.h>
#endif

#ifdef TRACY_ENABLE
#	include <tracy/Tracy.hpp>
#endif

#include "core/util/logging_macros.hpp"

module vkb.core;

#define VKB_MODULE_PURVIEW 1
#include "src/logging.cpp"
#include "src/profiling.cpp"
#include "src/strings.cpp"
