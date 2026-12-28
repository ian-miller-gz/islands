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
#include <chrono>
#include <test/gui/gui.run.hpp>
#include <thread>

void RUN::press(INPUT::KEYS::Action action, Flag shift, Flag control) {
  typed({{action, 0, control, shift}});
}

void RUN::strike(Whole letter, Flag alt) {
  typed({{INPUT::KEYS::TEXT, letter, true, false, alt}});
}

void RUN::over(Float letters, Flag down) {
  const auto at = spot(letters);
  aim(at.x, at.y);
  hold(down);
}

void RUN::click(Float letters) {
  GFX::Pass pass = {.viewport = WHOLE};
  for (const Flag down : {true, false}) {
    over(letters, down);
    GUI::poll();
    GUI::flush(sheet(), pass);
  }
}

void RUN::twice(STRING::Hot name, Float first, Float second) {
  click(first);
  click(second);
  look(name);
}

void RUN::twice(STRING::Hot name, Float at) { twice(name, at, at); }

void RUN::rest() {
  std::this_thread::sleep_for(std::chrono::milliseconds(450));
  CLOCK::stamp();
}
