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
#include <island/gui/events.internal.hpp>
#include <island/gui/backend.hpp>

namespace STATE = GUI::STATE;

auto GUI::place(Handle document, GFX::Viewport viewport, Whole window)
  -> Status {
  if (!live(document)) return 1;
  auto &pointer = STATE::documents[document].pointer;
  pointer.placed = true;
  pointer.placement = viewport;
  pointer.window = window;
  return 0;
}

auto GUI::place(Handle document, GFX::Viewport viewport) -> Status {
  return place(document, viewport, 0);
}

auto GUI::land(const Document &entry, Extent extent, Float x, Float y)
  -> Landed {
  const auto &rect = entry.pointer.placement;
  if (rect.w <= 0.0f || rect.h <= 0.0f || extent.w <= 0.0f || extent.h <= 0.0f)
    return {};
  Landed landed = {
    (x - rect.x) / rect.w * extent.w, (y - rect.y) / rect.h * extent.h};
  landed.inside = landed.x >= 0.0f && landed.x < extent.w && landed.y >= 0.0f &&
                  landed.y < extent.h;
  return landed;
}

auto GUI::GET::place(Handle document, Position at) -> Place {
  if (!live(document)) return {};
  const auto &pointer = STATE::documents[document].pointer;
  const auto extent = BACKEND::extent(document);
  if (!pointer.placed || extent.w <= 0.0f || extent.h <= 0.0f) return {};
  const auto &rect = pointer.placement;
  return {
    rect.x + at.x / extent.w * rect.w, rect.y + at.y / extent.h * rect.h,
    pointer.window, rect.w > 0.0f && rect.h > 0.0f};
}
