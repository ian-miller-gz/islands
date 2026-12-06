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
#include <island/graphics/windows.internal.hpp>

namespace {

using namespace GFX::WINDOWS::STAGES;

}  // namespace

auto GFX::WINDOWS::GET::asked(Whole window) -> Flag {
  const Stage stage = STAGES::get(window);
  return stage == ASKED || stage == OPEN || stage == STANDING;
}

auto GFX::WINDOWS::GET::standing(Whole window) -> Flag {
  return STAGES::get(window) == STANDING;
}

auto GFX::WINDOWS::GET::viewport(Whole window) -> GFX::Viewport {
  if (!standing(window)) return {};
  int width = 0, height = 0;
  STAGES::extent(window, &width, &height);
  return {0.0f, 0.0f, static_cast<Float>(width), static_cast<Float>(height)};
}

auto GFX::WINDOWS::GET::closing(Whole window) -> Flag {
  Entry *entry = held(window);
  if (entry == nullptr || !entry->closing) return false;
  entry->closing = false;
  return true;
}

auto GFX::WINDOWS::GET::focused(Whole window) -> Flag {
  const Entry *entry = held(window);
  return entry != nullptr && entry->focused;
}

auto GFX::WINDOWS::STAGES::get(Whole window) -> Stage {
  const GFX::WINDOWS::Entry *entry = held(window);
  return entry == nullptr ? NONE : entry->stage;
}

void GFX::WINDOWS::STAGES::set(Whole window, Stage stage) {
  if (GFX::WINDOWS::Entry *entry = held(window)) entry->stage = stage;
}

void GFX::WINDOWS::STAGES::extent(Whole window, int *width, int *height) {
  const GFX::WINDOWS::Entry *entry = held(window);
  *width = entry == nullptr ? 0 : entry->width;
  *height = entry == nullptr ? 0 : entry->height;
}
