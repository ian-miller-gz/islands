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
#include <island/window/backend/glfw/window.internal.hpp>

#include <dlfcn.h>

extern "C" struct _XDisplay *glfwGetX11Display();
extern "C" unsigned long glfwGetX11Window(GLFWwindow *);

namespace {

using Query = int (*)(
  _XDisplay *, unsigned long, unsigned long *, unsigned long *, int *, int *,
  int *, int *, unsigned int *);

constexpr STRING::Hot LIBRARY = "libX11.so.6", POINTER = "XQueryPointer";
constexpr unsigned int SHIFT = 1u, CONTROL = 4u, ALT = 8u;

auto asking() -> Query {
  static void *const library = dlopen(LIBRARY, RTLD_LAZY | RTLD_LOCAL);
  if (library == nullptr) return nullptr;
  return reinterpret_cast<Query>(dlsym(library, POINTER));
}

}  // namespace

auto WINDOW::BACKEND::GLFW::chord() -> INPUT::Chord {
  if (glfwGetPlatform() != GLFW_PLATFORM_X11) return {};
  static const Query query = ::asking();
  if (query == nullptr) return {};
  unsigned long root = 0, child = 0;
  int across = 0, down = 0, inward = 0, below = 0;
  unsigned int mask = 0;
  query(
    glfwGetX11Display(), glfwGetX11Window(window), &root, &child, &across,
    &down, &inward, &below, &mask);
  return {(mask & CONTROL) != 0, (mask & SHIFT) != 0, (mask & ALT) != 0};
}

#endif
