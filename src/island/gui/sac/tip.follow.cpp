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
#include <island/gui/tip.internal.hpp>

namespace STATE = GUI::STATE;
namespace TIP = GUI::TIP;

namespace {

constexpr Float GAP = 6.0f;

auto reached(GUI::Handle document, const GUI::Document &entry) -> String {
  const Flag heard = STATE::focused == document;
  if (!heard || entry.editing == GUI::PARENTLESS) return {};
  return entry.nodes[entry.editing].id;
}

struct Run {
  Float corner, size, box, room;
};

auto past(const Run &run) -> Float { return run.corner + run.size + GAP; }
auto before(const Run &run) -> Float { return run.corner - GAP - run.box; }

auto ends(const Run &run) -> Flag {
  return ::past(run) + run.box > run.room - GUI::TIP::MARGIN;
}

auto begins(const Run &run) -> Flag { return ::before(run) < GUI::TIP::MARGIN; }

auto middle(const Run &run) -> Float {
  return run.corner + (run.size - run.box) / 2;
}

}  // namespace

void GUI::TIP::follow(Handle document, Flag on) {
  if (live(document)) rested(document).follows = on;
}

void GUI::TIP::beside(Handle document, Side side) {
  if (live(document)) rested(document).side = side;
}

auto GUI::TIP::due(Handle document, const Document &entry) -> String {
  Rest &rest = rested(document);
  if (!rest.follows) return {};
  const String now = ::reached(document, entry);
  if (now != rest.reach.topic)
    rest.reach = {.topic = now, .since = STATE::polls};
  const Flag early = STATE::polls - rest.reach.since < REST;
  return now.empty() || early ? String() : answer(document, now);
}

auto GUI::TIP::seat(Handle document, const String &id, Extent box, Extent room)
  -> Position {
  const Position corner = GUI::GET::origin(document, id.c_str());
  const Extent own = GUI::GET::measured(document, id.c_str());
  const ::Run across = {corner.x, own.w, box.w, room.w};
  const ::Run down = {corner.y, own.h, box.h, room.h};
  const Side side = rested(document).side;
  if (side == EAST && !::ends(across)) return {::past(across), ::middle(down)};
  if (side == WEST && !::begins(across))
    return {::before(across), ::middle(down)};
  const Flag above = side == ABOVE ? !::begins(down) : ::ends(down);
  return {corner.x, above ? ::before(down) : ::past(down)};
}
