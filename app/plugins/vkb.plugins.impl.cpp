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

#include "common/vkb_module_prelude.h"

module vkb.plugins;

import :batch_mode;
import :benchmark_mode;
import :data_path;
import :file_logger;
import :force_close;
import :fps_logger;
import :gpu_selection;
import :screenshot;
import :shading_language_selection;
import :start_sample;
#ifdef VKB_BUILD_TESTS
import :start_test;
#endif
import :stop_after;
import :user_interface_options;
import :window_options;

import std.compat;
import vkb.core;
import vkb.filesystem;
import vkb.framework;

#define VKB_MODULE_PURVIEW 1
#include "batch_mode/batch_mode.cpp"
#include "benchmark_mode/benchmark_mode.cpp"
#include "data_path/data_path.cpp"
#include "file_logger/file_logger.cpp"
#include "force_close/force_close.cpp"
#include "fps_logger/fps_logger.cpp"
#include "gpu_selection/gpu_selection.cpp"
#include "screenshot/screenshot.cpp"
#include "shading_language_selection/shading_language_selection.cpp"
#include "start_sample/start_sample.cpp"
#ifdef VKB_BUILD_TESTS
#	include "start_test/start_test.cpp"
#endif
#include "stop_after/stop_after.cpp"
#include "user_interface_options/user_interface_options.cpp"
#include "window_options/window_options.cpp"

// clang-format on
