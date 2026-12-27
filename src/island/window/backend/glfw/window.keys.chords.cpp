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
#include <island.hpp>
#include <island/window/backend.hpp>

#if SR_WINDOW_BACKEND == SR_GLFW
#include <common/unicode.hpp>
#include <island/input.chord.hpp>
#include <island/window/backend/glfw/window.internal.hpp>

namespace {

using INPUT::CHORD::Key;

constexpr int FIRST = GLFW_KEY_APOSTROPHE, LAST = GLFW_KEY_WORLD_2;

auto named(int key) -> Whole {
  if (glfwGetKeyScancode(key) < 0) return 0;
  const char *name = glfwGetKeyName(key, 0);
  if (name == nullptr || *name == '\0') return 0;
  Whole index = 0;
  return UNICODE::decode(name, index);
}

auto board() -> Vector<Key> {
  Vector<Key> keys;
  for (int key = FIRST; key <= LAST; key += 1)
    keys.push_back({static_cast<Whole>(key), ::named(key)});
  return keys;
}

}  // namespace

auto WINDOW::BACKEND::GLFW::coded(int key) -> Whole {
  if (key < ::FIRST || key > ::LAST) return 0;
  return INPUT::CHORD::code({static_cast<Whole>(key), ::named(key)}, ::board());
}

auto WINDOW::BACKEND::GLFW::read(GLFWwindow *held, int mods) -> INPUT::Chord {
  const INPUT::Chord said = {
    (mods & GLFW_MOD_CONTROL) != 0, (mods & GLFW_MOD_SHIFT) != 0,
    (mods & GLFW_MOD_ALT) != 0};
  return meant(held, said);
}

#endif
