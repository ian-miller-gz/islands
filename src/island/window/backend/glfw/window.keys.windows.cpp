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

#include <cstdint>

struct HWND__;

namespace {

struct Message {
  HWND__ *window;
  unsigned int kind;
  std::uintptr_t word;
  std::intptr_t rest;
  unsigned long time;
  long x, y;
};

constexpr int SHIFT = 0x10, CONTROL = 0x11, ALT = 0x12;

constexpr unsigned int DEAD = 0x0103, KEEP = 0;

}  // namespace

extern "C" __declspec(dllimport) short __stdcall GetKeyState(int);
extern "C" __declspec(dllimport) int __stdcall PeekMessageW(
  void *, HWND__ *, unsigned int, unsigned int, unsigned int);

namespace {

auto down(int key) -> Flag { return GetKeyState(key) < 0; }

}  // namespace

auto WINDOW::BACKEND::GLFW::asked() -> std::optional<INPUT::Chord> {
  return INPUT::Chord{::down(::CONTROL), ::down(::SHIFT), ::down(::ALT)};
}

void WINDOW::BACKEND::GLFW::release() {}

auto WINDOW::BACKEND::GLFW::dead() -> Flag {
  ::Message next = {};
  return PeekMessageW(&next, nullptr, ::DEAD, ::DEAD, ::KEEP) != 0;
}

#endif
