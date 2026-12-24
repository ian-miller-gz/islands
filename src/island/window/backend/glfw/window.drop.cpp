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
#include <island/input.drop.hpp>
#include <island/window/backend/glfw/window.internal.hpp>
#include <utility>

static Vector<String> waiting;
static INPUT::Chord under;

static auto down(GLFWwindow *held, int left, int right) -> Flag {
  return glfwGetKey(held, left) == GLFW_PRESS ||
         glfwGetKey(held, right) == GLFW_PRESS;
}

static auto chord(GLFWwindow *held) -> INPUT::Chord {
  INPUT::Chord keys = WINDOW::BACKEND::GLFW::chord();
  keys.control |= down(held, GLFW_KEY_LEFT_CONTROL, GLFW_KEY_RIGHT_CONTROL);
  keys.shift |= down(held, GLFW_KEY_LEFT_SHIFT, GLFW_KEY_RIGHT_SHIFT);
  keys.alt |= down(held, GLFW_KEY_LEFT_ALT, GLFW_KEY_RIGHT_ALT);
  return keys;
}

static void drop(GLFWwindow *held, int count, const char **paths) {
  WINDOW::BACKEND::GLFW::stir();
  const Vector<String> dropped(paths, paths + count);
  if (glfwGetPlatform() != GLFW_PLATFORM_WAYLAND)
    return INPUT::DROP::land(dropped, chord(held));
  waiting = dropped;
  under = chord(held);
}

void WINDOW::BACKEND::GLFW::settle() {
  if (!waiting.empty()) INPUT::DROP::land(std::exchange(waiting, {}), under);
}

void WINDOW::BACKEND::GLFW::receive(GLFWwindow *held) {
  glfwSetDropCallback(held, &drop);
}

#endif
