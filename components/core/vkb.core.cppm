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

#include "core/platform/entrypoint_macros.hpp"
#include "core/util/error_macros.hpp"
#include "core/util/logging_macros.hpp"
#include "core/util/profiling_macros.hpp"

export module vkb.core;

import std;
import fmt;

#define VKB_MODULE_PURVIEW 1
#define VKB_EXPORT export

#include "core/platform/context.hpp"
#include "core/platform/entrypoint.hpp"
#include "core/util/error.hpp"
#include "core/util/hash.hpp"
#include "core/util/logging.hpp"
#include "core/util/profiling.hpp"
#include "core/util/strings.hpp"
