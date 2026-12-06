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
#include <algorithm>
#include <cmath>

void GUI::accept(
  Handle document, Document &entry, Whole index, Float x, Float y) {
  auto &pointer = entry.pointer;
  const Float pull =
    std::max(std::abs(x - pointer.grab.x), std::abs(y - pointer.grab.y));
  if (!pointer.dragged && pull < GUI::THRESHOLD) return;
  record(entry, index, Event::COMMITTED);
  pointer.commits.push_back(entry.nodes[index].id);
  seat(document, index, false);
  pointer.armed = PARENTLESS;
  pointer.dragged = true;
  pointer.regrab = index;
}

auto GUI::regrabbed(Document &entry, Whole index, Float x, Float y) -> Flag {
  auto &pointer = entry.pointer;
  if (pointer.regrab != index) return true;
  const auto &commits = pointer.commits;
  const auto &id = entry.nodes[index].id;
  if (std::find(commits.begin(), commits.end(), id) != commits.end())
    return false;
  pointer.regrab = PARENTLESS;
  pointer.grab = {x, y};
  pointer.grabbed = entry.nodes[index].properties.value;
  return true;
}

void GUI::leave(Handle document, Document &entry, Whole hit) {
  const auto cell = entry.editing;
  if (cell == PARENTLESS || !entry.seated || cell == hit) return;
  if (!entry.nodes[cell].live || entry.nodes[cell].kind != "dial") return;
  record(entry, cell, Event::COMMITTED);
  entry.pointer.commits.push_back(entry.nodes[cell].id);
  seat(document, PARENTLESS, false);
}
