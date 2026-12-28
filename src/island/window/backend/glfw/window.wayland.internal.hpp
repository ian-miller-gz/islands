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
#pragma once

#include <common.hpp>
#include <cstdint>

namespace WINDOW::BACKEND::GLFW::WAYLAND {

using Table = void (*)();
using Pointer = void *;

struct Library {
  Pointer (*create)(Pointer) = nullptr;
  int (*roundtrip)(Pointer, Pointer) = nullptr;
  int (*dispatch)(Pointer, Pointer) = nullptr;
  Pointer (*wrap)(Pointer) = nullptr;
  void (*unwrap)(Pointer) = nullptr;
  void (*assign)(Pointer, Pointer) = nullptr;
  Pointer (*construct)(Pointer, uint32_t, const void *, ...) = nullptr;
  int (*listen)(Pointer, const Table *, Pointer) = nullptr;
  void (*destroy)(Pointer) = nullptr;
  const void *registry = nullptr, *seat = nullptr, *keyboard = nullptr;
};

auto library() -> const Library *;

template <typename Function>
auto entry(Function *function) -> Table {
  return reinterpret_cast<Table>(function);
}

auto seated(Pointer display) -> Pointer;

void keyed(Pointer seat, Flag on);

}  // namespace WINDOW::BACKEND::GLFW::WAYLAND
