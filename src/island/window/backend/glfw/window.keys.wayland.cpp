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
#include <island/window/backend/glfw/window.wayland.internal.hpp>

#include <unistd.h>
#include <cstdint>

extern "C" struct wl_display *glfwGetWaylandDisplay();

namespace {

constexpr uint32_t KEYBOARD = 1;

constexpr uint32_t SHIFT = 1, CONTROL = 4, ALT = 8;

using namespace WINDOW::BACKEND::GLFW::WAYLAND;

Pointer queue = nullptr, keyboard = nullptr;
INPUT::Chord state;

void ignored() {}
void mapped(Pointer, Pointer, uint32_t, int file, uint32_t) { close(file); }
void left(Pointer, Pointer, uint32_t, Pointer) { state = {}; }

void modified(
  Pointer, Pointer, uint32_t, uint32_t pressed, uint32_t latched,
  uint32_t locked, uint32_t) {
  const uint32_t mask = pressed | latched | locked;
  state = {(mask & CONTROL) != 0, (mask & SHIFT) != 0, (mask & ALT) != 0};
}

const Table HEARD[] = {entry(mapped), ignored,         entry(left),
                       ignored,       entry(modified), ignored};

}  // namespace

void WINDOW::BACKEND::GLFW::WAYLAND::keyed(Pointer seat, Flag on) {
  if (on == (keyboard != nullptr)) return;
  if (!on) library()->destroy(keyboard);
  keyboard = nullptr;
  state = {};
  if (!on) return;
  keyboard = library()->construct(seat, KEYBOARD, library()->keyboard, nullptr);
  library()->listen(keyboard, HEARD, nullptr);
}

auto WINDOW::BACKEND::GLFW::WAYLAND::chord() -> std::optional<INPUT::Chord> {
  Pointer display = library() ? glfwGetWaylandDisplay() : nullptr;
  if (display == nullptr) return std::nullopt;
  if (queue == nullptr) queue = seated(display);
  library()->dispatch(display, queue);
  if (keyboard == nullptr) return std::nullopt;
  return state;
}

void WINDOW::BACKEND::GLFW::WAYLAND::forget() {
  queue = keyboard = nullptr;
  state = {};
}

#endif
