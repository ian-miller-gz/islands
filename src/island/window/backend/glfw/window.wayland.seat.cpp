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

#include <cstdint>

namespace {

constexpr STRING::Hot SEAT = "wl_seat";

constexpr uint32_t REGISTRY = 1, BIND = 0;

constexpr uint32_t VERSION = 1, KEYS = 2;

constexpr int TRIPS = 3;

using namespace WINDOW::BACKEND::GLFW::WAYLAND;

Pointer seat = nullptr;

void ignored() {}

void capable(Pointer, Pointer from, uint32_t able) {
  keyed(from, (able & KEYS) != 0);
}

const Table ABLE[] = {entry(capable), ignored};

void announced(
  Pointer, Pointer registry, uint32_t name, STRING::Hot kind, uint32_t) {
  if (seat != nullptr || String(kind) != SEAT) return;
  seat = library()->construct(
    registry, BIND, library()->seat, name, SEAT, VERSION, nullptr);
  library()->listen(seat, ABLE, nullptr);
}

const Table ANNOUNCED[] = {entry(announced), ignored};

}  // namespace

auto WINDOW::BACKEND::GLFW::WAYLAND::seated(Pointer display) -> Pointer {
  const Library &wayland = *library();
  seat = nullptr;
  Pointer queue = wayland.create(display);
  Pointer wrapper = wayland.wrap(display);
  wayland.assign(wrapper, queue);
  Pointer registry =
    wayland.construct(wrapper, REGISTRY, wayland.registry, nullptr);
  wayland.unwrap(wrapper);
  wayland.listen(registry, ANNOUNCED, nullptr);
  for (int trip = 0; trip < TRIPS; trip += 1) wayland.roundtrip(display, queue);
  return queue;
}

#endif
