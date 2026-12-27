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
#include <island/gui/events.field.internal.hpp>
#include <island/gui/events.internal.hpp>
#include <island/input.hpp>
#include <algorithm>

namespace STATE = GUI::STATE;

namespace {

void changed(GUI::Document &entry, Whole index) {
  const auto &id = entry.nodes[index].id;
  auto &edits = entry.pointer.edits;
  if (std::find(edits.begin(), edits.end(), id) != edits.end()) return;
  GUI::record(entry, index, GUI::Event::EDITED);
  edits.push_back(id);
}

}  // namespace

auto GUI::type(Handle document, Whole index, const INPUT::KEYS::Event &event)
  -> Flag {
  using namespace INPUT::KEYS;
  auto &entry = STATE::documents[document];
  if (
    event.action == UP || event.action == DOWN || event.action == PRIOR ||
    event.action == NEXT) {
    seat(document, PARENTLESS, false);
    return false;
  }
  if (event.action == ENTER) {
    record(entry, index, Event::COMMITTED);
    entry.pointer.commits.push_back(entry.nodes[index].id);
    if (entry.nodes[index].kind == "dial") seat(document, index, false);
    return true;
  }
  if (event.action == TEXT && event.codepoint == TAB) {
    const auto next = ring(entry, index);
    seat(document, next, entry.nodes[next].kind == "field");
    return true;
  }
  if (FIELD::fold(document, index, event)) ::changed(entry, index);
  return true;
}

auto GUI::typeable(const Node &node) -> Flag {
  return node.kind == "field" ||
         (node.kind == "dial" && !flagged(node.properties) &&
          node.properties.graphic != Dial::BAR);
}

void GUI::seat(Handle document, Document &entry, Whole hit) {
  const auto &node = entry.nodes[hit];
  if (!typeable(node)) {
    seat(document, PARENTLESS, false);
    return;
  }
  seat(document, hit, true);
  if (node.kind == "dial") {
    const auto end = node.properties.text.size();
    GUI::set(document, node.id.c_str(), GUI::Caret{static_cast<Whole>(end), 0});
    return;
  }
  choose(document, entry, hit);
}
