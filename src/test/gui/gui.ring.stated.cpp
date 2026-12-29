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
#include <iostream>
#include <island/gui/backend/selection.hpp>
#include <test/gui/gui.internal.hpp>

#if SR_GUI_BACKEND == SR_NATIVE

namespace {

constexpr STRING::Hot LAYOUT =
  "list menu x=8 y=8 w=200 h=58 rows=4\n"
  "button one x=8 y=80 w=100 h=20\n"
  "button two x=8 y=110 w=100 h=20\n"
  "list bare x=8 y=140 w=100 h=20 rows=0\n"
  "button last x=8 y=170 w=100 h=20\n";

constexpr GUI::Position TWO = {50.0f, 120.0f};
constexpr GUI::Position ROW = {50.0f, 15.0f};
constexpr GUI::Position GROUND = {500.0f, 400.0f};

using RING::tab;

auto turned() -> Status {
  Status status = check("all in turn", tab("menu"));
  status |= check("list wears the rim", RING::rimmed("menu"));
  status |= check("then one", tab("one"));
  status |= check("rim leaves the list", !RING::rimmed("menu"));
  status |= check("then two", tab("two"));
  status |= check("empty list passed by", tab("last"));
  status |= check("past the end the key stands", RING::ended(false));
  status |= check("back from the end", tab("last", true));
  status |= check("and on", tab("two", true));
  status |= check("to one", tab("one", true));
  status |= check("to the list", tab("menu", true));
  return status | check("and out before it", RING::ended(true));
}

auto worked() -> Status {
  tab("menu");
  RING::press({INPUT::KEYS::DOWN});
  Status status = check(
    "the reached list walks",
    GUI::GET::cursor(RING::sheet(), "menu") == 1 && RING::at("menu"));
  RING::press({INPUT::KEYS::TEXT, ' '});
  status |=
    check("Space takes its row", GUI::GET::activated(RING::sheet(), "menu"));
  tab("one");
  RING::press({INPUT::KEYS::TEXT, ' '});
  status |=
    check("Space is the click", GUI::GET::clicked(RING::sheet(), "one"));
  status |= check("one of them", GUI::GET::events(RING::sheet()).size() == 1);
  RING::press({INPUT::KEYS::DOWN});
  status |= check("an arrow is the list's", RING::at(""));
  return status | check("TAB goes on", tab("two"));
}

auto struck() -> Status {
  RING::click(::GROUND);
  Status status = check("a press lets go", RING::at(""));
  status |= check("and TAB goes on from there", tab("last"));
  RING::click(::TWO);
  status |= check("nothing reached after a click", RING::at(""));
  status |= check("TAB goes on from it", tab("last"));
  RING::click(::TWO);
  status |= check("or back", tab("one", true));
  RING::click(::ROW);
  return status | check("a row is its list", tab("one"));
}

}  // namespace

Status circled() {
  Status status = RING::load("stated", ::LAYOUT);
  status |= check("unstated: nothing", !tab("menu"));
  status |= check("no such node", GUI::ring(RING::sheet(), "no", true) != 0);
  status |= check("stated", GUI::ring(RING::sheet(), "", true) == 0);
  return status | ::turned() | ::worked() | ::struck() | RING::fenced();
}

#else

Status circled() {
  std::cout << "stated: rim drawn by native backend only" << std::endl;
  return 1;
}

#endif
