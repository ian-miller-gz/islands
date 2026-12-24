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
#include <test/gui/gui.internal.hpp>

namespace {

constexpr STRING::Hot TEXT =
  "style plate color=#101010ff edge=#202020ff\n"
  "style door style=plate edge=#303030ff\n"
  "style mark color=#404040ff\n"
  "panel sheet style=plate\n"
  "panel gate style=door\n"
  "panel own style=plate color=#505050ff\n";
constexpr GFX::Color DYED = {1.0f, 0.0f, 0.0f, 1.0f};

auto loaded(STRING::Hot name) -> GUI::Handle {
  const String source(TEXT);
  return GUI::load(name, Vector<Byte>(source.begin(), source.end()));
}

auto colour(GUI::Handle document, STRING::Hot id) -> GFX::Color {
  return GUI::GET::color(document, id);
}

Status spread(GUI::Handle document) {
  const auto own = colour(document, "own");
  const auto edge = GUI::GET::style(document, "door").edge;
  GUI::dye(GUI::LIGHT, {{"plate", "color", DYED}, {"mark", "edge", DYED}});
  Status status = check(
    "a dye reaches the style's nodes and the styles deriving from it",
    colour(document, "sheet") == DYED && colour(document, "gate") == DYED);
  status |= check(
    "a colour written outright and a stated key stand",
    colour(document, "own") == own &&
      GUI::GET::style(document, "door").edge == edge);
  status |= check(
    "a dye adds no key its style never stated",
    GUI::GET::style(document, "mark").edge == GFX::COLORS::WHITE);
  return status;
}

Status followed(GUI::Handle document) {
  GUI::set(document, "sheet", GUI::Style{"mark"});
  const auto mark = GUI::GET::style(document, "mark").color;
  GUI::dye(GUI::LIGHT, {{"plate", "color", {0.0f, 1.0f, 0.0f, 1.0f}}});
  return check(
    "a node follows the style it wears now", colour(document, "sheet") == mark);
}

}  // namespace

Status dyed() {
  const auto document = ::loaded("dyed");
  const auto plain = ::colour(document, "gate");
  Status status = ::spread(document) | ::followed(document);
  const auto later = ::loaded("later");
  status |= check(
    "a document loaded under the dyes reads them",
    ::colour(later, "sheet") == ::colour(document, "gate") &&
      ::colour(later, "sheet") != plain);
  GUI::dye(GUI::DARK, {{"plate", "color", DYED}});
  status |=
    check("the other theme's dyes wait", ::colour(document, "gate") != DYED);
  GUI::dye(GUI::LIGHT, {});
  GUI::dye(GUI::DARK, {});
  status |= check(
    "an empty set gives the sheet back", ::colour(document, "gate") == plain);
  GUI::remove(document);
  GUI::remove(later);
  return status;
}
