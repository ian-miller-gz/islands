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
#include <island/window/backend.hpp>

#if SR_WINDOW_BACKEND == SR_GLFW
#include <algorithm>
#include <cmath>
#include <island/window/backend/glfw/window.internal.hpp>

void WINDOW::BACKEND::resize(Whole w, Whole h) {
  if (!GET::live() || GET::fullscreen()) return;
  GLFW::fit(GLFW::window, static_cast<int>(w), static_cast<int>(h));
}

void WINDOW::BACKEND::least(Whole w, Whole h) {
  if (!GET::live()) return;
  int wide = static_cast<int>(w), high = static_cast<int>(h);
  if (GLFWmonitor *monitor = GLFW::screen()) {
    int width = 0, height = 0;
    glfwGetMonitorWorkarea(monitor, nullptr, nullptr, &width, &height);
    wide = std::min(wide, width);
    high = std::min(high, height);
  }
  const GLFW::Ratio ratio = GLFW::ratio(GLFW::window);
  glfwSetWindowSizeLimits(
    GLFW::window, static_cast<int>(std::lround(wide / ratio.x)),
    static_cast<int>(std::lround(high / ratio.y)), GLFW_DONT_CARE,
    GLFW_DONT_CARE);
  if (GET::fullscreen() || GET::maximized()) return;
  int width = 0, height = 0;
  GET::size(&width, &height);
  if (width < wide || height < high)
    GLFW::fit(GLFW::window, std::max(width, wide), std::max(height, high));
}

void WINDOW::BACKEND::GLFW::fit(GLFWwindow *held, int width, int height) {
  const Ratio ratio = GLFW::ratio(held);
  glfwSetWindowSize(
    held, static_cast<int>(std::lround(width / ratio.x)),
    static_cast<int>(std::lround(height / ratio.y)));
}

#endif
