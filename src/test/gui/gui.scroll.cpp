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
#include <iostream>
#include <test/gui/gui.internal.hpp>

namespace {

GUI::Handle sheet = GUI::NONE;

constexpr STRING::Hot LAYOUT =
  "field path x=8 y=8 w=88 h=24\n"
  "panel plate x=8 y=80 w=20 h=20 visible=false\n";
constexpr STRING::Hot RUN = "abcdefghijklmnopqrstuvwxyz";
constexpr Whole LETTERS = 26;
constexpr Float LINE = 12.0f, ADVANCE = 8.0f;
constexpr Float FIRST = 12.0f;
constexpr Float ROW = 20.0f;

auto shown() -> String {
  GUI::poll();
  inked();
  GFX::Pass pass = {.viewport = WHOLE};
  GUI::flush(::sheet, pass);
  const auto runs = inked();
  return runs.empty() ? String("-") : runs.front().text;
}

void look(STRING::Hot name) {
  const String letters = ::shown();
  const auto caret = GUI::GET::caret(::sheet, "path");
  std::cout << "scroll " << name << ": shows=" << letters
            << " caret=" << caret.at << "," << caret.from << std::endl;
}

void over(Float letters, Flag down) {
  aim(::FIRST + letters * ::ADVANCE, ::ROW);
  hold(down);
}

void press(INPUT::KEYS::Action action, Whole times = 1) {
  typed(Vector<INPUT::KEYS::Event>(times, {action, 0, false, false}));
}

void driven() {
  ::press(INPUT::KEYS::HOME);
  ::look("home");
  ::press(INPUT::KEYS::RIGHT, 8);
  ::look("within");
  ::press(INPUT::KEYS::RIGHT);
  ::look("moves");
  ::press(INPUT::KEYS::END);
  ::look("end");
  ::press(INPUT::KEYS::LEFT, 3);
  ::look("back");
  typed({{INPUT::KEYS::END}, {INPUT::KEYS::TEXT, '!'}});
  ::look("types");
  ::press(INPUT::KEYS::ERASE);
  ::look("erases");
}

void pointed() {
  ::over(5.0f, true);
  ::look("aims");
  ::over(5.0f, false);
  ::look("lands");
  ::over(5.0f, true);
  ::look("grabs");
  ::over(-2.0f, true);
  ::look("sweeps");
  ::over(-3.0f, true);
  ::look("further");
  ::over(-3.0f, false);
  ::look("kept");
}

}  // namespace

Status scrolled() {
  const String layout = LAYOUT, run = RUN;
  rescale(1.0f);
  metrics(::LINE, ::ADVANCE);
  ::sheet = GUI::load("scroll", Vector<Byte>(layout.begin(), layout.end()));
  Status status = check("scroll load", ::sheet != GUI::NONE);
  status |= check("place", GUI::place(::sheet, WHOLE) == 0);
  status |= check("run", GUI::set(::sheet, "path", GUI::Text{run}) == 0);
  ::look("rests");
  status |= check(
    "caret", GUI::set(::sheet, "path", GUI::Caret{LETTERS, LETTERS}) == 0);
  ::look("shows its end");
  status |= check("focus", GUI::focus(::sheet, true) == 0);
  status |= check("seat", GUI::edit(::sheet, "path") == 0);
  ::driven();
  ::pointed();
  status |=
    check("a new box", GUI::set(::sheet, "plate", GUI::Visibility{true}) == 0);
  ::look("recompiled");
  status |= check("short", GUI::set(::sheet, "path", GUI::Text{"abc"}) == 0);
  ::look("fits");
  return status;
}
