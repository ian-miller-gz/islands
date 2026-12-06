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
  INPUT::POINTER::move(static_cast<Float>(x), static_cast<Float>(y));
}

#endif
