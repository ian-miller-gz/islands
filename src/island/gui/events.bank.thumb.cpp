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
#include <island/gui/nga.internal.hpp>
#include <island/gui/backend.hpp>
#include <algorithm>
#include <cmath>

namespace STATE = GUI::STATE;

static constexpr Float SPAN = 2.0f;
static constexpr Float BROAD = 6.0f, REACH = 12.0f;
static constexpr Float HALF = 0.5f;

namespace {

const Whole LIST = GUI::BACKEND::row("list");
const Whole ITEM = GUI::BACKEND::row("item");

struct Thumb {
  Float height = 0.0f, down = 0.0f, span = 0.0f;
  Whole tail = 0;
};

auto marked(GUI::Handle document, Whole index) -> Thumb {
  const auto &list = GUI::STATE::documents[document].nodes[index].properties;
  const Whole window = GUI::fits(document, index);
  if (!list.scroll || window == 0 || list.rows <= window) return {};
  const Float height = GUI::BACKEND::measured(document, index).h;
  const Float rows = static_cast<Float>(list.rows);
  const Float span =
    std::max(SPAN, std::round(height * static_cast<Float>(window) / rows));
  const Float room = std::max(0.0f, height - span);
  const Float down = std::round(height * static_cast<Float>(list.first) / rows);
  return {height, std::min(down, room), span, list.rows - window};
}

auto rimmed(
  GUI::Handle document, const GUI::Document &entry, Whole index, Float x,
  Float y) -> Flag {
  if (!GUI::covered(document, entry, index, x, y)) return false;
  const Float scale = GUI::NGA::scaled(document, index).w;
  const Float east = GUI::BACKEND::origin(document, index).x +
                     GUI::BACKEND::measured(document, index).w * scale;
  return x >= east - REACH * scale;
}

auto pressed(const GUI::Document &entry, Whole hit) -> Whole {
  if (hit == GUI::PARENTLESS) return hit;
  const auto &node = entry.nodes[hit];
  if (node.row == ::LIST) return hit;
  const Flag part = node.row == ::ITEM || node.rim;
  const Flag under =
    node.parent != GUI::PARENTLESS && entry.nodes[node.parent].row == ::LIST;
  return part && under ? node.parent : GUI::PARENTLESS;
}

}  // namespace

auto GUI::haul(Handle document, Document &entry, Whole hit, Float x, Float y)
  -> Flag {
  auto &pointer = entry.pointer;
  pointer.listened = ::pressed(entry, hit);
  const auto index = pointer.listened;
  if (index == PARENTLESS || !::rimmed(document, entry, index, x, y))
    return false;
  const Thumb mark = ::marked(document, index);
  if (mark.tail == 0) return false;
  const Float scale = NGA::scaled(document, index).h;
  const Float at = (y - BACKEND::origin(document, index).y) / scale;
  const Flag on = at >= mark.down && at < mark.down + mark.span;
  pointer.hauling = index;
  pointer.hauled = on ? at - mark.down : mark.span * HALF;
  haul(document, entry, y);
  return true;
}

void GUI::haul(Handle document, Document &entry, Float y) {
  const auto index = entry.pointer.hauling;
  if (!entry.nodes[index].live) return;
  const Thumb mark = ::marked(document, index);
  const Float room = mark.height - mark.span;
  if (mark.tail == 0 || room <= 0.0f) return;
  const Float scale = NGA::scaled(document, index).h;
  const Float at = (y - BACKEND::origin(document, index).y) / scale;
  const Float share =
    std::clamp((at - entry.pointer.hauled) / room, 0.0f, 1.0f);
  const auto first =
    static_cast<Whole>(std::round(share * static_cast<Float>(mark.tail)));
  set(document, entry.nodes[index].id.c_str(), Scroll{first});
}

void GUI::hoist(Handle document, Whole index) {
  const auto id = STATE::documents[document].nodes[index].id;
  const String mark = String(id) + ".scroll";
  const auto list = STATE::documents[document].nodes[index].properties;
  const Whole window = fits(document, index);
  const Flag wanted = list.scroll && window > 0 && list.rows > window;
  Whole seat = PARENTLESS;
  if (find(document, mark.c_str(), seat) == 0) {
    if (
      STATE::documents[document].nodes[seat].kind != "panel" ||
      STATE::documents[document].nodes[seat].parent != index)
      return;
  } else {
    if (!wanted) return;
    if (NODES::create(document, id.c_str(), "panel", mark.c_str()) != 0) return;
    if (find(document, mark.c_str(), seat) != 0) return;
    set(document, mark.c_str(), NORTHEAST);
    set(document, mark.c_str(), Depth{1.0f});
    set(document, mark.c_str(), Border{0.0f});
  }
  STATE::documents[document].nodes[seat].rim = true;
  set(document, mark.c_str(), Visibility{wanted});
  if (!wanted) return;
  const auto &pointer = STATE::documents[document].pointer;
  const Flag near =
    pointer.hauling == index || (pointer.inside && !pointer.down &&
                                 ::rimmed(
                                   document, STATE::documents[document], index,
                                   pointer.spot.x, pointer.spot.y));
  const Thumb stands = ::marked(document, index);
  set(document, mark.c_str(), Extent{near ? BROAD : SPAN, stands.span});
  set(document, mark.c_str(), Position{0.0f, stands.down});
  set(document, mark.c_str(), list.edge);
}
