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
#include <island.hpp>
#include <island/window/backend.hpp>

#if SR_WINDOW_BACKEND == SR_GLFW
#include <island/input.chord.hpp>
#include <island/window/backend/glfw/window.internal.hpp>

namespace {

GLFWwindow *focused = nullptr;

auto down(GLFWwindow *held, int left, int right) -> Flag {
  return glfwGetKey(held, left) == GLFW_PRESS ||
         glfwGetKey(held, right) == GLFW_PRESS;
}

}  // namespace

auto WINDOW::BACKEND::GLFW::meant(GLFWwindow *held, const INPUT::Chord &said)
  -> INPUT::Chord {
  if (glfwGetPlatform() != GLFW_PLATFORM_WIN32) return said;
  return INPUT::CHORD::meant(
    said, ::down(held, GLFW_KEY_LEFT_CONTROL, GLFW_KEY_RIGHT_CONTROL),
    glfwGetKey(held, GLFW_KEY_RIGHT_ALT) == GLFW_PRESS);
}

void WINDOW::BACKEND::GLFW::change(
  GLFWwindow *held, int key, INPUT::Chord chord) {
  if (glfwGetPlatform() == GLFW_PLATFORM_WIN32)
    return INPUT::KEYS::modify(chord);
  const auto own = [held, key](Flag &on, int left, int right) {
    if (key == left || key == right) on = ::down(held, left, right);
  };
  own(chord.control, GLFW_KEY_LEFT_CONTROL, GLFW_KEY_RIGHT_CONTROL);
  own(chord.shift, GLFW_KEY_LEFT_SHIFT, GLFW_KEY_RIGHT_SHIFT);
  own(chord.alt, GLFW_KEY_LEFT_ALT, GLFW_KEY_RIGHT_ALT);
  INPUT::KEYS::modify(chord);
}

void WINDOW::BACKEND::GLFW::focus(GLFWwindow *held, Flag on) {
  if (on) {
    ::focused = held;
    return;
  }
  if (::focused == held) ::focused = nullptr;
  INPUT::KEYS::modify({});
}

void WINDOW::BACKEND::GLFW::lose(GLFWwindow *held) {
  if (::focused == held) focus(held, false);
}

void WINDOW::BACKEND::GLFW::refresh() {
  if (::focused == nullptr) return;
  if (const auto said = asked()) INPUT::KEYS::modify(meant(::focused, *said));
}

#endif
