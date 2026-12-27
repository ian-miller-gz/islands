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
#include <island/input.hpp>
#include <island/window/backend/glfw/window.internal.hpp>

namespace {

GLFWwindow *stood = nullptr;

}  // namespace

auto WINDOW::BACKEND::GLFW::reporting() -> GLFWwindow * {
  if (stood != nullptr && number(stood) == EXTRAS::MAIN) stood = nullptr;
  return stood == nullptr ? window : stood;
}

void WINDOW::BACKEND::GLFW::stand(GLFWwindow *held) {
  if (held == reporting()) return;
  stood = held;
  INPUT::POINTER::stand(number(held));
  double x = 0, y = 0;
  glfwGetCursorPos(held, &x, &y);
  move(held, x, y);
}

auto WINDOW::BACKEND::GLFW::ratio(GLFWwindow *held) -> Ratio {
  int width = 0, height = 0, wide = 0, high = 0;
  glfwGetWindowSize(held, &width, &height);
  glfwGetFramebufferSize(held, &wide, &high);
  if (width <= 0 || height <= 0 || wide <= 0 || high <= 0) return {};
  return {double(wide) / width, double(high) / height};
}

void WINDOW::BACKEND::GLFW::move(GLFWwindow *held, double x, double y) {
  const Ratio ratio = GLFW::ratio(held);
  INPUT::POINTER::move(
    static_cast<Float>(x * ratio.x), static_cast<Float>(y * ratio.y));
}

#endif
