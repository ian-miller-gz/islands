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
#include <island/gui/backend/native/native.internal.hpp>

namespace {

auto standing(const GUI::Document &entry, Whole index) -> Float {
  Float z = 0.0f;
  for (auto at = index; at != GUI::PARENTLESS; at = entry.nodes[at].parent)
    z += entry.nodes[at].properties.z;
  return z;
}

auto inside(const GUI::Document &entry, Whole index) -> Flag {
  for (auto at = index; at != GUI::PARENTLESS; at = entry.nodes[at].parent)
    if (entry.nodes[at].properties.modal) return true;
  return false;
}

}  // namespace

void GUI::BACKEND::NATIVE::lift(
  const Document &entry, Chrome &chrome, Whole index) {
  auto &slot = chrome.slots[index];
  if (entry.modal == PARENTLESS || !slot.shown) return;
  const auto depth = ::standing(entry, index);
  const Flag raised = ::inside(entry, index) || depth > entry.veiling;
  slot.z = raised ? depth + LIFT : depth;
}

void GUI::BACKEND::NATIVE::lift(const Document &entry, Chrome &chrome) {
  if (entry.modal == PARENTLESS) return;
  for (Whole index = 0; index < entry.nodes.size(); index += 1)
    if (entry.nodes[index].live) lift(entry, chrome, index);
}
