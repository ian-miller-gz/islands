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
#include <island/gui/events.internal.hpp>
#include <island/gui/backend.hpp>

namespace STATE = GUI::STATE;

namespace {

const Whole LIST = GUI::BACKEND::row("list");

auto owner(const GUI::Document &entry, Whole hit) -> Whole {
  for (Whole at = hit; at != GUI::PARENTLESS; at = entry.nodes[at].parent)
    if (entry.nodes[at].row == ::LIST) return at;
  return hit;
}

}  // namespace

auto GUI::ring(Handle document, STRING::Hot within, Flag open) -> Status {
  Whole node = PARENTLESS;
  if (!live(document)) return 1;
  if (*within != '\0' && find(document, within, node) != 0) return 1;
  auto &ring = STATE::documents[document].ring;
  if (!ring.stated || ring.open != open || ring.within != within)
    ring = {.stated = true, .open = open, .within = within};
  return 0;
}

auto GUI::inside(const Document &entry, Whole index) -> Flag {
  const auto &within = entry.ring.within;
  if (within.empty()) return true;
  for (Whole at = entry.nodes[index].parent; at != PARENTLESS;
       at = entry.nodes[at].parent)
    if (entry.nodes[at].id == within) return true;
  return false;
}

auto GUI::stop(const Document &entry, Whole index) -> Flag {
  const auto &node = entry.nodes[index];
  const Flag column = node.row == ::LIST && node.properties.rows > 0;
  return (column || reachable(node)) && shown(entry, index) &&
         inside(entry, index);
}

void GUI::part(Handle document) {
  auto &entry = STATE::documents[document];
  if (entry.ring.stated && entry.editing != PARENTLESS)
    entry.ring.last = entry.nodes[entry.editing].id;
  seat(document, PARENTLESS, false);
}

void GUI::lapse(Handle document) {
  const auto &entry = STATE::documents[document];
  if (!entry.live || !entry.ring.stated || entry.editing == PARENTLESS) return;
  if (!stop(entry, entry.editing)) part(document);
}

void GUI::lapse() {
  for (Handle document = 0; document < STATE::documents.size(); document += 1)
    lapse(document);
}

void GUI::strike(Handle document, Document &entry, Whole hit) {
  if (!entry.ring.stated) return;
  if (!entry.seated) part(document);
  if (hit != PARENTLESS) entry.ring.last = entry.nodes[::owner(entry, hit)].id;
}
