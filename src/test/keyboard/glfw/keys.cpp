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
#include <island/window/backend.hpp>

#if SR_WINDOW_BACKEND == SR_GLFW
#include <test/keyboard/library.glfw.hpp>

namespace {

namespace LIBRARY = KEYBOARD::LIBRARY;
using LIBRARY::state;

struct Leaning {
  int code;
  Flag INPUT::Chord::*holds;
};

constexpr Leaning LEANING[] = {
  {GLFW_KEY_LEFT_CONTROL, &INPUT::Chord::control},
  {GLFW_KEY_LEFT_SHIFT, &INPUT::Chord::shift},
  {GLFW_KEY_LEFT_ALT, &INPUT::Chord::alt}};

char stand[2];

}  // namespace

auto LIBRARY::window() -> GLFWwindow * {
  return reinterpret_cast<GLFWwindow *>(&::stand[0]);
}

auto LIBRARY::further() -> GLFWwindow * {
  return reinterpret_cast<GLFWwindow *>(&::stand[1]);
}

auto LIBRARY::mask(const INPUT::Chord &chord) -> int {
  return (chord.control ? GLFW_MOD_CONTROL : 0) |
         (chord.shift ? GLFW_MOD_SHIFT : 0) | (chord.alt ? GLFW_MOD_ALT : 0);
}

void LIBRARY::key(
  int code, Flag down, const INPUT::Chord &before, const INPUT::Chord &after) {
  const auto &said = state.platform == GLFW_PLATFORM_WIN32 ? after : before;
  down ? (void)state.down.insert(code) : (void)state.down.erase(code);
  state.key(window(), code, code, down ? GLFW_PRESS : GLFW_RELEASE, mask(said));
}

void LIBRARY::lean(const INPUT::Chord &chord, Flag down) {
  INPUT::Chord held = down ? INPUT::Chord{} : chord;
  for (const auto &one : ::LEANING) {
    if (!(chord.*one.holds)) continue;
    const INPUT::Chord before = held;
    held.*one.holds = down;
    key(one.code, down, before, held);
  }
}

#endif
