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
#include <iomanip>
#include <iostream>
#include <test/gui/gui.internal.hpp>

namespace {

GUI::Handle bench = GUI::NONE;

constexpr STRING::Hot LAYOUT = "graph sheet anchor=stretch x=20 y=20 w=0 h=0\n";
constexpr Float FOOT = 60.0f;

void look(STRING::Hot name) {
  GUI::poll();
  GFX::Pass pass = {.viewport = WHOLE};
  GUI::flush(::bench, pass);
  const auto size = GUI::GET::measured(::bench, "sheet");
  const auto press = GUI::NGA::GET::pressed(::bench, "sheet");
  std::cout << std::fixed << std::setprecision(1) << "stretched " << name
            << ": measured=" << size.w << "x" << size.h << " board='"
            << press.board << "' at=" << press.x << "," << press.y << std::endl;
}

void at(Float x, Float y, Flag down) {
  aim(x * 2.0f, y * 2.0f);
  hold(down);
}

}  // namespace

Status stretched() {
  const String layout = LAYOUT;
  rescale(2.0f);
  ::bench = GUI::load("stretched", Vector<Byte>(layout.begin(), layout.end()));
  Status status = check("stretched load", ::bench != GUI::NONE);
  status |= check("place", GUI::place(::bench, WHOLE) == 0);
  ::at(0.0f, 0.0f, false);
  ::look("rest");
  ::at(140.0f, 160.0f, true);
  ::look("whole");
  ::at(140.0f, 160.0f, false);
  status |=
    check("inset", GUI::set(::bench, "sheet", GUI::Extent{0.0f, ::FOOT}) == 0);
  ::look("inset");
  ::at(140.0f, 160.0f, true);
  ::look("inset pressed");
  ::at(140.0f, 160.0f, false);
  status |= check(
    "pan", GUI::NGA::set(::bench, "sheet", GUI::NGA::Pan{20.0f, 10.0f}) == 0);
  status |=
    check("zoom", GUI::NGA::set(::bench, "sheet", GUI::NGA::Zoom{2.0f}) == 0);
  ::look("viewed");
  ::at(140.0f, 160.0f, true);
  ::look("viewed inset pressed");
  ::at(140.0f, 160.0f, false);
  return status;
}
