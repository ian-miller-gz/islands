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
#include <island/window/backend/glfw/window.internal.hpp>

#include <algorithm>

using WINDOW::BACKEND::GLFW::window;

namespace {
struct Placement {
  int x, y, width, height;
};

auto shared(GLFWmonitor *monitor, const Placement &stood) -> long {
  const GLFWvidmode *mode = glfwGetVideoMode(monitor);
  if (!mode) return 0;
  int left = 0, top = 0;
  glfwGetMonitorPos(monitor, &left, &top);
  const long wide = std::min(stood.x + stood.width, left + mode->width) -
                    std::max(stood.x, left);
  const long high = std::min(stood.y + stood.height, top + mode->height) -
                    std::max(stood.y, top);
  return wide > 0 && high > 0 ? wide * high : 0;
}
}  // namespace

auto WINDOW::BACKEND::GLFW::screen() -> GLFWmonitor * {
  if (GLFWmonitor *told = entered()) return told;
  if (glfwGetPlatform() == GLFW_PLATFORM_WAYLAND)
    return glfwGetPrimaryMonitor();
  Placement stood = {};
  glfwGetWindowPos(window, &stood.x, &stood.y);
  glfwGetWindowSize(window, &stood.width, &stood.height);
  int count = 0;
  GLFWmonitor **monitors = glfwGetMonitors(&count);
  GLFWmonitor *best = glfwGetPrimaryMonitor();
  long most = 0;
  for (int at = 0; at < count; ++at)
    if (const long area = ::shared(monitors[at], stood); area > most) {
      most = area;
      best = monitors[at];
    }
  return best;
}

#endif
