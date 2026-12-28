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
#include <test/gui/gui.run.hpp>

namespace {

using namespace INPUT::KEYS;

constexpr STRING::Hot EACH = "aé€😀z";
constexpr Whole ACUTE = 0xE9, OGONEK = 0x105, EURO = 0x20AC, FACE = 0x1F600;
constexpr Whole CONTROL = 0x85, INSIDE = 2;
const Vector<Event> LETTERS = {{TEXT, 'a'},     {TEXT, ACUTE}, {TEXT, EURO},
                               {TEXT, CONTROL}, {TEXT, FACE},  {TEXT, 'z'}};

void spelled() {
  typed(::LETTERS);
  RUN::look("types");
  RUN::press(LEFT);
  RUN::look("left");
  RUN::press(LEFT);
  RUN::look("left again");
  RUN::press(LEFT, true);
  RUN::look("selects");
  typed({{TEXT, ::OGONEK}});
  RUN::look("replaces");
  RUN::press(ERASE);
  RUN::look("erases");
  RUN::press(DELETE);
  RUN::look("deletes");
  RUN::press(HOME);
  RUN::look("home");
  typed({{RIGHT}, {RIGHT}});
  RUN::look("right");
}

Status lent() {
  RUN::write(::EACH);
  typed({{HOME}, {RIGHT}, {RIGHT, 0, false, true}, {RIGHT, 0, false, true}});
  RUN::look("reaches");
  RUN::strike(INPUT::BINDINGS::keys["GUI::copy"]);
  RUN::look("copies");
  Status status = check("copied whole", clipping() == "é€");
  clipped("ą\t\n\xC3ó\x80\xF0\x9F.");
  RUN::strike(INPUT::BINDINGS::keys["GUI::paste"]);
  RUN::look("pastes");
  RUN::strike(INPUT::BINDINGS::keys["GUI::all"], true);
  RUN::look("leaves");
  return status | check("passed on", GUI::GET::passed(RUN::sheet()).alt);
}

void split() {
  RUN::write(::EACH);
  GUI::set(RUN::sheet(), "name", GUI::Caret{::INSIDE, ::INSIDE + ::INSIDE});
  RUN::look("set inside");
  GUI::set(RUN::sheet(), "name", GUI::Caret{1, 1});
  RUN::write("é");
  RUN::look("run inside");
  RUN::write("a\xC3z");
  typed({{END}, {LEFT}, {ERASE}});
  RUN::look("broken byte goes");
}

}  // namespace

Status accents() {
  Status status =
    RUN::open("accents", "field name x=8 y=8 w=88 h=24\n", "name");
  RUN::turn("name", 8.0f, 20.0f);
  ::spelled();
  status |= ::lent();
  ::split();
  accented();
  return status;
}
