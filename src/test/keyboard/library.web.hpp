#pragma region COPYRIGHT
/* ===========================================================================
 *              (C) Copyright 2025 - Islands-Engine - Ian Miller             *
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

#include <common.hpp>
#include <emscripten/html5.h>
#include <test/keyboard/keyboard.internal.hpp>

namespace KEYBOARD::LIBRARY {

struct State {
  em_key_callback_func down = nullptr, up = nullptr;
  em_mouse_callback_func press = nullptr, release = nullptr;
  em_wheel_callback_func wheel = nullptr;
  Flag signing = false;
};

extern State state;

void key(
  const String &code, const String &key, const INPUT::Chord &chord, Flag down);

}  // namespace KEYBOARD::LIBRARY
