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
#include <algorithm>

namespace STATE = GUI::STATE;

namespace {

constexpr Whole SPACE = ' ';

auto beyond(const GUI::Document &entry, Whole from, Flag back) -> Whole {
  const Whole count = entry.nodes.size();
  if (back) {
    for (Whole at = std::min(from, count); at-- > 0;)
      if (GUI::stop(entry, at)) return at;
    return GUI::PARENTLESS;
  }
  for (Whole at = from + 1; at < count; at += 1)
    if (GUI::stop(entry, at)) return at;
  return GUI::PARENTLESS;
}

}  // namespace

auto GUI::tab(Handle document, const INPUT::KEYS::Event &event) -> Flag {
  auto &entry = STATE::documents[document];
  Whole from = entry.editing;
  if (from == PARENTLESS) find(document, entry.ring.last.c_str(), from);
  Whole next = ::beyond(entry, from, event.shift);
  if (next == PARENTLESS && !entry.ring.open)
    next = ::beyond(entry, PARENTLESS, event.shift);
  entry.ring.last.clear();
  const Flag found = next != PARENTLESS;
  seat(document, next, found && entry.nodes[next].kind == "field");
  return found;
}

auto GUI::meant(const Document &entry, const INPUT::KEYS::Event &event)
  -> INPUT::KEYS::Event {
  const Flag struck = event.action == INPUT::KEYS::TEXT &&
                      event.codepoint == ::SPACE && !event.control &&
                      !event.alt;
  if (!entry.ring.stated || !struck || entry.seated) return event;
  if (entry.editing == PARENTLESS) return event;
  const auto &node = entry.nodes[entry.editing];
  if (node.kind != "button" && node.kind != "list") return event;
  return {INPUT::KEYS::ENTER};
}
