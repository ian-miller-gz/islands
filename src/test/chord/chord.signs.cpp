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
#include <common.hpp>
#include <island/input.chord.hpp>
#include <test/chord/chord.internal.hpp>

namespace {

namespace KEYS = INPUT::KEYS;
using INPUT::Chord;

constexpr Chord BOTH = {true, false, true};

void strike(Whole code) {
  KEYS::stroke();
  KEYS::push({KEYS::TEXT, code, true, false, true});
}

auto typed(const Vector<KEYS::Event> &events, Whole sign) -> Flag {
  return events.size() == 1 && events[0].codepoint == sign &&
         !KEYS::chorded(events[0]);
}

auto meant() -> Status {
  const Chord altgr = INPUT::CHORD::meant(BOTH, false, true);
  const Chord hand = INPUT::CHORD::meant(BOTH, true, false);
  const Chord three = INPUT::CHORD::meant(BOTH, true, true);
  const Chord alone = INPUT::CHORD::meant({false, false, true}, false, true);
  const Chord unkeyed = INPUT::CHORD::meant(BOTH, false, false);
  const Flag stands = hand.control && hand.alt && three.control && alone.alt;
  return TEST::check(
           "AltGr is neither Control nor Alt",
           !altgr.control && !altgr.alt && stands) |
         TEST::check(
           "both stand while the right Alt is up",
           unkeyed.control && unkeyed.alt);
}

auto written() -> Status {
  strike('Q');
  KEYS::write('@');
  const Flag sign = typed(KEYS::drain(), '@');
  strike('I');
  const auto chord = KEYS::drain();
  return TEST::check("a stroke that writes a sign is no chord", sign) |
         TEST::check(
           "a stroke that writes nothing stays one",
           chord.size() == 1 && chord[0].control && chord[0].alt);
}

auto apart() -> Status {
  strike('I');
  KEYS::stroke();
  KEYS::write('a');
  const auto poll = KEYS::drain();
  strike('I');
  KEYS::drain();
  KEYS::write('a');
  return TEST::check(
           "a chord stands beside the character of the next stroke",
           poll.size() == 2 && poll[0].alt && poll[1].codepoint == 'a') |
         TEST::check(
           "a chord already taken is not taken back",
           typed(KEYS::drain(), 'a'));
}

auto plain() -> Status {
  KEYS::stroke();
  KEYS::push({KEYS::TEXT, 'Z', true});
  KEYS::write('a');
  const auto events = KEYS::drain();
  return TEST::check(
    "a chord with Control alone is never taken back",
    events.size() == 2 && events[0].control && events[1].codepoint == 'a');
}

}  // namespace

auto TEST::signs() -> Status {
  return ::meant() | ::written() | ::apart() | ::plain();
}
