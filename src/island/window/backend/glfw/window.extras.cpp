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
#define GLFW_INCLUDE_VULKAN
#include <island/input.hpp>
#include <algorithm>
#include <cmath>
#include <island/window/backend/glfw/window.internal.hpp>

namespace {

using WINDOW::BACKEND::EXTRAS::MAIN;

Vector<GLFWwindow *> extras;

auto held(Whole window) -> GLFWwindow * {
  return window > MAIN && window <= extras.size() ? extras[window - 1]
                                                  : nullptr;
}

}  // namespace

auto WINDOW::BACKEND::GLFW::number(GLFWwindow *held) -> Whole {
  for (Whole at = 0; at < extras.size(); at += 1)
    if (extras[at] != nullptr && extras[at] == held) return at + 1;
  return MAIN;
}

void WINDOW::BACKEND::GLFW::dress(GLFWcursor *cursor) {
  glfwSetCursor(window, cursor);
  for (auto *extra : extras)
    if (extra != nullptr) glfwSetCursor(extra, cursor);
}

auto WINDOW::BACKEND::EXTRAS::open(
  Whole window, STRING::Hot title, int width, int height) -> Flag {
  if (GLFW::window == nullptr || window == MAIN || ::held(window)) return false;
  if (width <= 0 || height <= 0) return false;
  glfwWindowHint(GLFW_VISIBLE, visible ? GLFW_TRUE : GLFW_FALSE);
  glfwWindowHint(GLFW_DECORATED, GLFW_TRUE);
  const GLFW::Ratio ratio = GLFW::ratio(GLFW::window);
  auto *made = glfwCreateWindow(
    std::max(1, static_cast<int>(std::lround(width / ratio.x))),
    std::max(1, static_cast<int>(std::lround(height / ratio.y))), title,
    nullptr, nullptr);
  if (made == nullptr) return false;
  GLFW::wire(made);
  GLFW::track(made);
  if (extras.size() < window) extras.resize(window, nullptr);
  extras[window - 1] = made;
  return true;
}

void WINDOW::BACKEND::EXTRAS::shut(Whole window) {
  auto *extra = ::held(window);
  if (extra == nullptr) return;
  extras[window - 1] = nullptr;
  if (GLFW::reporting() == GLFW::window) INPUT::POINTER::stand(MAIN);
  GLFW::lose(extra);
  glfwDestroyWindow(extra);
}

void WINDOW::BACKEND::EXTRAS::raise(Whole window) {
  if (auto *extra = ::held(window)) glfwFocusWindow(extra);
}

void WINDOW::BACKEND::EXTRAS::resize(Whole window, int width, int height) {
  if (auto *extra = ::held(window)) GLFW::fit(extra, width, height);
}

void WINDOW::BACKEND::EXTRAS::sweep() {
  for (Whole at = 0; at < extras.size(); at += 1) shut(at + 1);
  extras.clear();
}

void WINDOW::BACKEND::EXTRAS::GET::size(Whole window, int *width, int *height) {
  *width = *height = 0;
  if (auto *extra = ::held(window))
    glfwGetFramebufferSize(extra, width, height);
}

auto WINDOW::BACKEND::EXTRAS::GET::closing(Whole window) -> Flag {
  auto *extra = ::held(window);
  if (extra == nullptr || !glfwWindowShouldClose(extra)) return false;
  glfwSetWindowShouldClose(extra, GLFW_FALSE);
  return true;
}

auto WINDOW::BACKEND::EXTRAS::GET::focused(Whole window) -> Flag {
  auto *extra = ::held(window);
  return extra != nullptr && glfwGetWindowAttrib(extra, GLFW_FOCUSED);
}

#if SR_GFX_BACKEND == SR_VULKAN
VkSurfaceKHR WINDOW::BACKEND::EXTRAS::SURFACE::create(
  VkInstance instance, Whole window) {
  VkSurfaceKHR surface = VK_NULL_HANDLE;
  auto *extra = ::held(window);
  if (extra == nullptr) return surface;
  if (glfwCreateWindowSurface(instance, extra, nullptr, &surface) != VK_SUCCESS)
    return VK_NULL_HANDLE;
  return surface;
}
#endif

#endif
