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
#include <island/window/backend/glfw/window.internal.hpp>

#include <generated/libraries.hpp>
#ifndef SR_LIBRARIES
#error "generated/libraries.hpp states no SR_LIBRARIES"
#endif

using WINDOW::BACKEND::GLFW::window;

extern "C" unsigned long glfwGetX11Window(GLFWwindow *);

auto WINDOW::BACKEND::GET::parent() -> Native {
  if (glfwGetPlatform() != GLFW_PLATFORM_X11) return NONE;
  return glfwGetX11Window(window);
}

#if SR_LIBRARIES == SR_VENDORED
extern "C" int islandsCarryWindow(GLFWwindow *);

extern "C" GLFWmonitor *islandsWindowMonitor(GLFWwindow *);

extern "C" int islandsOutlineWindow(GLFWwindow *, const int *, int);

auto WINDOW::BACKEND::GLFW::carried() -> Flag {
  return islandsCarryWindow(window) != 0;
}

auto WINDOW::BACKEND::GLFW::entered() -> GLFWmonitor * {
  return islandsWindowMonitor(window);
}

auto WINDOW::BACKEND::GLFW::cut(const int *areas, int count) -> int {
  return islandsOutlineWindow(window, areas, count);
}
#else
auto WINDOW::BACKEND::GLFW::carried() -> Flag { return false; }
auto WINDOW::BACKEND::GLFW::entered() -> GLFWmonitor * { return nullptr; }
auto WINDOW::BACKEND::GLFW::cut(const int *, int) -> int { return 0; }
#endif

#endif
