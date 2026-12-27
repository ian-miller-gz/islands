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
#include <island/window/backend.hpp>

#if SR_WINDOW_BACKEND == SR_GLFW
#include <common/unicode.hpp>
#include <test/keyboard/library.glfw.hpp>

using KEYBOARD::LIBRARY::state;

KEYBOARD::LIBRARY::State KEYBOARD::LIBRARY::state;

extern "C" {

struct wl_display *glfwGetWaylandDisplay() {
  return reinterpret_cast<struct wl_display *>(&state);
}

int glfwGetPlatform() { return state.platform; }
void glfwPollEvents() {}
int glfwWindowShouldClose(GLFWwindow *) { return GLFW_FALSE; }
void glfwWindowHint(int, int) {}
void glfwDestroyWindow(GLFWwindow *) {}
void glfwGetCursorPos(GLFWwindow *, double *x, double *y) { *x = *y = 0; }
void glfwGetWindowSize(GLFWwindow *, int *w, int *h) { *w = *h = 1; }
void glfwGetFramebufferSize(GLFWwindow *, int *w, int *h) { *w = *h = 1; }

GLFWwindow *glfwCreateWindow(
  int, int, const char *, GLFWmonitor *, GLFWwindow *) {
  return KEYBOARD::LIBRARY::further();
}

int glfwGetKey(GLFWwindow *, int key) {
  return state.down.contains(key) ? GLFW_PRESS : GLFW_RELEASE;
}

int glfwGetKeyScancode(int key) {
  const Flag none = key > GLFW_KEY_GRAVE_ACCENT && key < GLFW_KEY_WORLD_1;
  return none ? -1 : key;
}

const char *glfwGetKeyName(int key, int) {
  static String name;
  const Whole sign = static_cast<Whole>(key);
  const Flag letter = key >= GLFW_KEY_A && key <= GLFW_KEY_Z;
  name = UNICODE::encode(
    sign == state.place ? state.bears
    : letter            ? sign + ('a' - 'A')
                        : sign);
  return name.c_str();
}

GLFWkeyfun glfwSetKeyCallback(GLFWwindow *, GLFWkeyfun given) {
  return std::exchange(state.key, given);
}

GLFWcharfun glfwSetCharCallback(GLFWwindow *, GLFWcharfun given) {
  return std::exchange(state.character, given);
}

GLFWcursorposfun glfwSetCursorPosCallback(
  GLFWwindow *, GLFWcursorposfun given) {
  return std::exchange(state.motion, given);
}

GLFWmousebuttonfun glfwSetMouseButtonCallback(
  GLFWwindow *, GLFWmousebuttonfun given) {
  return std::exchange(state.button, given);
}

GLFWscrollfun glfwSetScrollCallback(GLFWwindow *, GLFWscrollfun given) {
  return std::exchange(state.wheel, given);
}

GLFWwindowfocusfun glfwSetWindowFocusCallback(
  GLFWwindow *, GLFWwindowfocusfun given) {
  return std::exchange(state.focus, given);
}
}

#endif
