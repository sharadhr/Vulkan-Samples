/* Copyright (c) 2018-2026, Arm Limited and Contributors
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

#define LOGGER_FORMAT "[%^%l%$] %v"
#define PROJECT_NAME "VulkanSamples"

#define LOGI(...) vkb::logging::info(__VA_ARGS__);
#define LOGW(...) vkb::logging::warn(__VA_ARGS__);
#define LOGE(...) vkb::logging::error(__VA_ARGS__);
#define LOGD(...) vkb::logging::debug(__VA_ARGS__);
