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
#include <test/gui/gui.run.hpp>

namespace {

using namespace INPUT::KEYS;

constexpr STRING::Hot LAYOUT =
  "field name x=8 y=8 w=200 h=24\n"
  "field path x=8 y=40 w=88 h=24\n"
  "dial gain x=8 y=72 w=88 h=24 least=0 most=1 value=0.5 resting=0.25\n";

using RUN::twice;

void chosen() {
  RUN::write("un  café-bar, 3");
  RUN::look("laid");
  twice("word", 6.0f);
  twice("last letter", 7.9f);
  twice("sign", 8.6f);
  twice("blanks", 3.0f);
  twice("near", 5.0f, 5.5f);
  twice("apart", 5.0f, 6.0f);
  twice("first letter", 0.0f);
  twice("past the end", 20.0f);
  RUN::click(6.0f);
  twice("third click", 6.0f);
  RUN::click(6.0f);
  RUN::rest();
  RUN::click(6.0f);
  RUN::look("late");
}

void replaced() {
  RUN::rest();
  RUN::click(6.0f);
  RUN::click(6.0f);
  typed({{TEXT, 'x'}});
  RUN::look("replaced");
  RUN::write("");
  twice("nothing", 0.0f);
}

void slid() {
  RUN::turn("path", 8.0f, 52.0f);
  RUN::write("aaaaaaa bb cccccc");
  RUN::look("rests");
  twice("scrolled", 9.0f);
}

void turned() {
  RUN::turn("gain", 8.0f, 84.0f);
  RUN::click(4.0f);
  RUN::click(4.0f);
  std::cout << "word dial: value=" << GUI::GET::value(RUN::sheet(), "gain")
            << std::endl;
}

}  // namespace

Status worded() {
  CLOCK::stamp();
  const Status status = RUN::open("word", LAYOUT, "name");
  RUN::turn("name", 8.0f, 20.0f);
  ::chosen();
  ::replaced();
  kinds();
  ::slid();
  ::turned();
  stepped();
  return status;
}
