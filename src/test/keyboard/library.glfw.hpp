#pragma region COPYRIGHT
/* ===========================================================================
 * (C) Copyright 2025 - Islands-Engine - Ian Miller, Intermodal Software LLC *
 =============================================================================
 *  This program is free software: you can redistribute it and/or modify     *
 *  it under the terms of the GNU Affero General Public License as           *
 *  published by the Free Software Foundation, either version 3 of the       *
 *  License, or (at your option) any later version.                          *
 *                                                                           *
 *  This program is distributed in the hope that it will be useful,          *
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of           *
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the            *
 *  GNU Affero General Public License for more details.                      *
 *                                                                           *
 *  You should have received a copy of the GNU Affero General Public License *
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.   *
 ============================================================================*/
#pragma endregion
#pragma once

#include <GLFW/glfw3.h>
#include <common.hpp>
#include <cstdint>
#include <set>
#include <test/keyboard/keyboard.internal.hpp>
#include <utility>

namespace KEYBOARD::LIBRARY {

struct State {
  int platform = GLFW_PLATFORM_X11;
  std::set<int> down;
  Whole place = 0;
  Whole bears = 0;
  GLFWkeyfun key = nullptr;
  GLFWcharfun character = nullptr;
  GLFWcursorposfun motion = nullptr;
  GLFWmousebuttonfun button = nullptr;
  GLFWscrollfun wheel = nullptr;
  GLFWwindowfocusfun focus = nullptr;
};

extern State state;

auto window() -> GLFWwindow *;
auto further() -> GLFWwindow *;

auto mask(const INPUT::Chord &chord) -> int;

void key(
  int code, Flag down, const INPUT::Chord &before, const INPUT::Chord &after);

void lean(const INPUT::Chord &chord, Flag down);

void compose(Flag standing, Flag keyed, uint32_t mask = 0);

auto composed() -> Status;

auto dead() -> Status;

}  // namespace KEYBOARD::LIBRARY
