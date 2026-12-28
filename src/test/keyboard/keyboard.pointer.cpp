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
#include <test/keyboard/keyboard.internal.hpp>

auto KEYBOARD::entered() -> Status {
  const auto one = [](Flag pad, const INPUT::Chord &chord) {
    enter(chord, pad);
    const auto events = heard();
    return events.size() == 1 && events[0].action == INPUT::KEYS::ENTER &&
           events[0].pad == pad && same(events[0].chord, chord) &&
           !INPUT::KEYS::chorded(events[0]);
  };
  return check("Enter says what it was struck under", one(false, CONTROL)) |
         check("and the number pad's says which it is", one(true, {}));
}

auto KEYBOARD::pointed() -> Status {
  press(CONTROL);
  heard();
  const Flag pressed = same(INPUT::GET::pointer().chord, CONTROL);
  turn(CONTROL);
  heard();
  const Flag control = INPUT::GET::pointer().control;
  turn(ALT);
  heard();
  const auto &pointer = INPUT::GET::pointer();
  return check("a press has the keys it landed under", pressed) |
         check("a notch has its Control", control) |
         check("and its Alt alone", pointer.alt && !pointer.control);
}
