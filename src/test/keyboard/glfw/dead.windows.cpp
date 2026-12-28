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
#include <cstdint>
#include <test/keyboard/library.glfw.hpp>

struct HWND__;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall PostThreadMessageW(
  unsigned long, unsigned int, std::uintptr_t, std::intptr_t);
extern "C" __declspec(dllimport) int __stdcall PeekMessageW(
  void *, HWND__ *, unsigned int, unsigned int, unsigned int);

namespace {

constexpr unsigned int DEAD = 0x0103, TAKE = 1;

constexpr Whole MESSAGE = 64;
constexpr KEYBOARD::Stroke TILDE = {'2', '2', KEYBOARD::BOTH};

}  // namespace

auto KEYBOARD::LIBRARY::dead() -> Status {
  alignas(std::uintptr_t) char message[::MESSAGE];
  windows(true);
  PostThreadMessageW(GetCurrentThreadId(), ::DEAD, '~', 0);
  strike(::TILDE);
  Status status = check("a dead sign strikes no chord", heard().empty());
  PeekMessageW(message, nullptr, ::DEAD, ::DEAD, ::TAKE);
  strike(::TILDE);
  status |= check("and none is a chord", chorded('2', BOTH));
  windows(false);
  return status;
}

#endif
