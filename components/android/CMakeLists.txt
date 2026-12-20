# Copyright (c) 2023, Thomas Atkinson
#
# SPDX-License-Identifier: Apache-2.0
#
# Licensed under the Apache License, Version 2.0 the "License";
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# Import game-activity static lib inside the game-activity_static prefab module.
find_package(game-activity REQUIRED CONFIG)

vkb__register_component(
    NAME android_platform
    HEADERS
        include/android/context.hpp
    SRC
        src/context.cpp
        src/entrypoint.cpp
    LINK_LIBS
        vkb__core
        log
        android
        game-activity::game-activity_static
    MODULE_SRC
        vkb.core.android.cpp
    MODULE_LINK_LIBS
        vkb__core_module
        log
        android
        game-activity::game-activity_static
)

add_definitions(-DVULKAN_HPP_TYPESAFE_CONVERSION=1)