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
#include <island/midi/backend/selection.hpp>
#include "midi.internal.hpp"

#if SR_MIDI_BACKEND == SR_ALSA
#include <island/midi/backend/alsa/ports.internal.hpp>
#include <unistd.h>

namespace {
constexpr Whole SEATS = 4;
}  // namespace

auto spoken() -> Flag {
  String home, first, other;
  if (!nest(home, first, other)) return false;
  MIDI::BACKEND::home = home;
  MIDI::close();
  const Vector<MIDI::Device> roster = MIDI::GET::devices();
  Flag ok = roster.size() == 2 && roster[0].name == roster[0].node &&
            roster[0].node == String(MIDI::BACKEND::NODE) + "0D0";
  Vector<MIDI::Message> into(SEATS);
  ok = ok && MIDI::read(into) == 0 && MIDI::GET::ports() == 2;
  const MIDI::Handle out = MIDI::OUTPUT::create(roster[0].name);
  ok = ok && out != MIDI::OUTPUT::NONE;
  ok = ok && MIDI::OUTPUT::create("nowhere") == MIDI::OUTPUT::NONE;
  MIDI::OUTPUT::send(out, {MIDI::Message::NOTE_ON, 2, 0x3C, 0x40});
  MIDI::OUTPUT::send(out, {MIDI::Message::PROGRAM, 2, 0x05, 0});
  ok = ok && MIDI::read(into) == 2 &&
       matches(into[0], MIDI::Message::NOTE_ON, 2, 0x3C, 0x40) &&
       matches(into[1], MIDI::Message::PROGRAM, 2, 0x05, 0);
  MIDI::OUTPUT::remove(out);
  MIDI::OUTPUT::send(out, {MIDI::Message::NOTE_OFF, 2, 0x3C, 0});
  ok = ok && MIDI::read(into) == 0;
  MIDI::close();
  ok = ok && MIDI::GET::ports() == 0;
  unlink(first.c_str());
  unlink(other.c_str());
  rmdir(home.c_str());
  return ok && MIDI::GET::devices().empty();
}
#else
auto spoken() -> Flag {
  return MIDI::GET::devices().empty() &&
         MIDI::OUTPUT::create("nowhere") == MIDI::OUTPUT::NONE;
}
#endif
