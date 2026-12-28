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
#include <island/gui/events.field.internal.hpp>
#include <island/gui/events.internal.hpp>
#include <cmath>

void GUI::choose(Handle document, Document &entry, Whole index) {
  constexpr Float WOBBLE = 5.0f;
  auto &pointer = entry.pointer;
  const auto &properties = entry.nodes[index].properties;
  const Float x = pointer.grab.x;
  const Flag still = std::abs(x - pointer.tapped) <= WOBBLE;
  if (doubles(pointer, index, 0) && still) {
    pointer.armed = PARENTLESS;
    const auto [from, to] = FIELD::word(properties.text, pointer.caret);
    GUI::set(document, entry.nodes[index].id.c_str(), Caret{to, from});
    return;
  }
  land(document, entry, index, x);
  pointer.tapped = x;
  pointer.caret = properties.caret;
}
