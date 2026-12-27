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
#include <island/window/backend/glfw/window.internal.hpp>
#include <island/window/backend/glfw/window.wayland.internal.hpp>
#include <map>
#include <test/keyboard/library.glfw.hpp>

namespace {

using namespace WINDOW::BACKEND::GLFW::WAYLAND;

struct Display {
  Flag standing = false;
  Flag keyed = false;
  uint32_t mask = 0;
  char registry = 0, seat = 0, keyboard = 0;
  std::map<Pointer, const Table *> heard;
};

Display display;

constexpr uint32_t KEYBOARDS = 2;

template <typename... Types>
void call(Table entry, Types... values) {
  reinterpret_cast<void (*)(Types...)>(entry)(values...);
}

auto construct(Pointer, uint32_t, const void *kind, ...) -> Pointer {
  return const_cast<Pointer>(kind);
}

auto listen(Pointer object, const Table *table, Pointer) -> int {
  display.heard[object] = table;
  return 0;
}

auto roundtrip(Pointer, Pointer) -> int {
  const Pointer none = nullptr, seat = &display.seat;
  if (const Table *able = display.heard[seat])
    call(able[0], none, seat, display.keyed ? KEYBOARDS : 0u);
  else
    call(display.heard[&display.registry][0], none, none, 1u, "wl_seat", 1u);
  return 0;
}

auto dispatch(Pointer, Pointer) -> int {
  const Pointer none = nullptr;
  if (const Table *keys = display.heard[&display.keyboard])
    call(keys[4], none, none, 0u, display.mask, 0u, 0u, 0u);
  return 0;
}

const Library LIBRARY = {
  .create = [](Pointer from) { return from; },
  .roundtrip = roundtrip,
  .dispatch = dispatch,
  .wrap = [](Pointer from) { return from; },
  .unwrap = [](Pointer) {},
  .assign = [](Pointer, Pointer) {},
  .construct = construct,
  .listen = listen,
  .destroy = [](Pointer) {},
  .registry = &display.registry,
  .seat = &display.seat,
  .keyboard = &display.keyboard};

}  // namespace

auto WINDOW::BACKEND::GLFW::WAYLAND::library() -> const Library * {
  return ::display.standing ? &::LIBRARY : nullptr;
}

void KEYBOARD::LIBRARY::compose(Flag standing, Flag keyed, uint32_t mask) {
  if (!standing) forget(), ::display = {};
  ::display.standing = standing;
  ::display.keyed = keyed;
  ::display.mask = mask;
}

#endif
