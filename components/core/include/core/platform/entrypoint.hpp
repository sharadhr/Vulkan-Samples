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
#	include "core/platform/context.hpp"
#	include "core/platform/entrypoint_macros.hpp"
#endif

#ifndef VKB_EXPORT
#	define VKB_EXPORT
#endif

// Platform specific entrypoint definitions
// Applications should use CUSTOM_MAIN to define their own main function
// Definitions added by core/CMakeLists.txt

#if defined(PLATFORM__ANDROID)
VKB_EXPORT std::unique_ptr<vkb::PlatformContext> create_platform_context(android_app *state);
#elif defined(PLATFORM__WINDOWS)
VKB_EXPORT std::unique_ptr<vkb::PlatformContext> create_platform_context(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, INT nCmdShow);
#elif defined(PLATFORM__LINUX) || defined(PLATFORM__MACOS)
VKB_EXPORT std::unique_ptr<vkb::PlatformContext> create_platform_context(int argc, char **argv);
#else
#	ifndef VKB_MODULE_PURVIEW
#		include <stdexcept>
#	endif
#endif
