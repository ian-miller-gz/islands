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

namespace {
constexpr int PICTURE = 2;
Vector<WINDOW::Area> standing;
Flag clear = false;
}  // namespace

auto WINDOW::BACKEND::outline(const Vector<Area> &areas) -> Flag {
  if (!GLFW::window) return false;
  Vector<int> numbers;
  for (const auto &area : areas)
    for (const Whole number : {area.x, area.y, area.w, area.h})
      numbers.push_back(static_cast<int>(number));
  const int answer = GLFW::cut(numbers.data(), static_cast<int>(areas.size()));
  standing = answer != 0 ? areas : Vector<Area>{};
  clear = answer == PICTURE && !areas.empty();
  return answer != 0;
}

void WINDOW::BACKEND::GLFW::whole() {
  standing.clear();
  clear = false;
}

auto WINDOW::BACKEND::GET::outline() -> const Vector<Area> & {
  return standing;
}

auto WINDOW::BACKEND::GET::sheer() -> Flag { return clear; }

#endif
