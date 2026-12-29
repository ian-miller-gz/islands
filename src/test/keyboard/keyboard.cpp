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
#include <test/keyboard/keyboard.internal.hpp>

namespace {

using namespace KEYBOARD;

constexpr Whole YA = 0x44F, UMLAUT = 0xF6, FACE = 0x1F600, EURO = 0x20AC;

auto lettered() -> Status {
  strike({'Y', 'z', CONTROL});
  Status status =
    check("German Ctrl+Z is the key marked Z", chorded('Z', CONTROL));
  strike({'Z', 'y', CONTROL});
  status |= check("and Ctrl+Y the key marked Y", chorded('Y', CONTROL));
  strike({'Z', YA, CONTROL});
  status |= check("a Russian Ctrl+Z goes by place", chorded('Z', CONTROL));
  strike({'Z', YA, BOTH});
  status |= check("and so does Ctrl+Alt+Z", chorded('Z', BOTH));
  strike({'I', 'i', BOTH});
  return status | check("Ctrl+Alt+I keeps its Alt", chorded('I', BOTH));
}

auto written() -> Status {
  strike({';', UMLAUT, {}, UMLAUT});
  Status status = check("a letter above ASCII is typed", typed(UMLAUT));
  strike({'E', 'e', {}, FACE});
  return status | check("and one of four bytes", typed(FACE));
}

auto signs() -> Status {
  windows(true);
  third({'Q', 'q', {}, '@'});
  Status status = check("AltGr's @ is text", typed('@'));
  third({'E', 'e', {}, EURO});
  status |= check("AltGr's euro sign is text", typed(EURO));
  strike({'Q', 'q', BOTH, '@'});
  status |= check("left Ctrl+Alt writes the same @", typed('@'));
  strike({'I', 'i', BOTH});
  status |= check("and is a chord where it writes none", chorded('I', BOTH));
  windows(false);
  return status;
}

}  // namespace

auto KEYBOARD::same(const INPUT::Chord &one, const INPUT::Chord &other)
  -> Flag {
  return one.control == other.control && one.shift == other.shift &&
         one.alt == other.alt;
}

auto KEYBOARD::check(STRING::Hot name, Flag right) -> Status {
  std::cout << (right ? "PASS " : "FAIL ") << name << std::endl;
  return right ? 0 : 1;
}

auto KEYBOARD::chorded(Whole code, INPUT::Chord chord) -> Flag {
  const auto events = heard();
  return events.size() == 1 && events[0].codepoint == code &&
         same({events[0].control, events[0].shift, events[0].alt}, chord);
}

auto KEYBOARD::menued(INPUT::Chord chord) -> Flag {
  const auto events = heard();
  return events.size() == 1 && events[0].action == INPUT::KEYS::MENU &&
         events[0].codepoint == 0 &&
         same({events[0].control, events[0].shift, events[0].alt}, chord);
}

auto KEYBOARD::typed(Whole sign) -> Flag { return chorded(sign, {}); }

int main() {
  begin();
  return ::lettered() | ::written() | ::signs() | entered() | pointed() |
         apart();
}
