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
#include <island/process.internal.hpp>
#include <island/run.hpp>
#include <island/window/backend.hpp>

namespace {

constexpr Float UNSEEN = 60;

auto attended() -> Flag {
  if (WINDOW::GET::focused()) return true;
  for (Whole window = 1; window <= GFX::WINDOWS::STAGES::count(); ++window)
    if (GFX::WINDOWS::GET::focused(window)) return true;
  return false;
}

}  // namespace

void ISLAND::rest() {
  if (RUN::frames || !WINDOW::visible) return;
  if (RUN::unfocused > 0 && !::attended())
    return WINDOW::wait(1 / RUN::unfocused);
  if (GFX::WINDOWS::MAIN::shrunk) WINDOW::wait(1 / UNSEEN);
}
