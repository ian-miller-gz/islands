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
#include <algorithm>

namespace STATE = GUI::STATE;

namespace {

struct Bearer {
  GUI::Handle document = GUI::NONE;
  Flag primary = false, other = false;
};
Bearer bearer;

auto covers(GUI::Handle document, Float x, Float y, Flag yields) -> Flag {
  const auto &entry = STATE::documents[document];
  GUI::fold(entry, x, y);
  return std::ranges::any_of(entry.claims, [&](Whole index) {
    return entry.nodes[index].properties.yields == yields &&
           GUI::covered(document, entry, index, x, y);
  });
}

auto over(Whole window, Float x, Float y, Flag yields) -> GUI::Handle {
  GUI::Handle found = GUI::NONE;
  for (GUI::Handle document = 0; document < STATE::documents.size();
       document += 1) {
    const auto &entry = STATE::documents[document];
    if (!entry.live || entry.claims.empty() || !entry.pointer.placed) continue;
    if (entry.pointer.window != window) continue;
    const auto at = GUI::land(entry, GUI::BACKEND::extent(document), x, y);
    if (!at.inside || !::covers(document, at.x, at.y, yields)) continue;
    if (found == GUI::NONE || STATE::documents[found].drawn < entry.drawn)
      found = document;
  }
  return found;
}

auto over(Whole window, Float x, Float y) -> GUI::Handle {
  const auto found = ::over(window, x, y, false);
  if (found != GUI::NONE) return found;
  const auto last = ::over(window, x, y, true);
  if (last == GUI::NONE || GUI::GET::under(x, y, last)) return GUI::NONE;
  return last;
}

auto standing(GUI::Handle document) -> GUI::Handle {
  return GUI::live(document) ? document : GUI::NONE;
}

auto owned(const INPUT::Pointer &hand) -> GUI::Owners {
  if (STATE::claimed != GUI::NONE) return {STATE::claimed, STATE::claimed};
  const Flag held = ::bearer.primary || ::bearer.other;
  const auto stood =
    held ? ::standing(::bearer.document) : ::over(hand.window, hand.x, hand.y);
  if (!hand.rose.on || ::bearer.other) return {stood, stood};
  const auto press = ::over(hand.window, hand.rose.x, hand.rose.y);
  const Flag again = hand.fell.on && hand.left;
  return {again ? stood : press, press};
}

}  // namespace

auto GUI::claim(Handle document, Flag on) -> Status {
  if (!live(document)) return 1;
  if (on) {
    STATE::claimed = document;
    return 0;
  }
  if (STATE::claimed == document) STATE::claimed = NONE;
  return 0;
}

auto GUI::owners(const INPUT::Pointer &hand) -> Owners {
  const auto owners = ::owned(hand);
  ::bearer = {owners.press, hand.left, hand.middle || hand.right};
  return owners;
}

auto GUI::share(const INPUT::Pointer &hand, Owners owners, Handle document)
  -> INPUT::Pointer {
  INPUT::Pointer part = hand;
  if (!owns(owners.release, document)) part.fell = {};
  if (owns(owners.press, document)) return part;
  part.rose = {};
  part.left = part.middle = part.right = false;
  return part;
}

auto GUI::GET::claimed() -> Handle {
  if (STATE::claimed != NONE) return STATE::claimed;
  for (Handle document = 0; document < STATE::documents.size(); document += 1) {
    const auto &entry = STATE::documents[document];
    const auto &pointer = entry.pointer;
    if (!entry.live || !(pointer.resting || pointer.holding)) continue;
    if (::covers(document, pointer.spot.x, pointer.spot.y, false))
      return document;
  }
  return ::standing(::bearer.document);
}
