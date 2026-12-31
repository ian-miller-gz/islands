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
#include <island/graphics/windows.hpp>
#include <island/state.hpp>
#include <island/window/backend.hpp>
#include <threads/shared.hpp>

namespace {
THREADS::Shared<Flag> held = false;
THREADS::Shared<Flag> latched = false;
}  // namespace

GFX::WINDOWS::Mode GFX::WINDOWS::MAIN::mode = GFX::WINDOWS::Mode::FULL;
int GFX::WINDOWS::MAIN::width = 0;
int GFX::WINDOWS::MAIN::height = 0;
Flag GFX::WINDOWS::MAIN::shrunk = false;

auto GFX::WINDOWS::MAIN::viewport() -> GFX::Viewport {
  return {0.0f, 0.0f, static_cast<Float>(width), static_cast<Float>(height)};
}

void GFX::WINDOWS::MAIN::hold(Flag on) {
  held = on;
  if (!on) latched = false;
}

auto GFX::WINDOWS::MAIN::closing() -> Flag {
  const Flag asked = latched;
  if (asked) latched = false;
  return asked;
}

void GFX::WINDOWS::MAIN::shut() { ISLAND::STATE::terminate = true; }

auto GFX::WINDOWS::MAIN::asked() -> Flag {
  if (!held) return true;
  latched = true;
  WINDOW::stay();
  return false;
}
