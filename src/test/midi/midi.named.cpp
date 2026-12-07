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
#include <fcntl.h>
#include <unistd.h>

namespace {
constexpr Whole SEATS = 4;

auto poke(Integer node, const Vector<Whole> &tape) -> Flag {
  Vector<Byte> raw;
  for (const Whole byte : tape) raw.push_back(static_cast<Byte>(byte));
  return write(node, raw.data(), raw.size()) ==
         static_cast<ssize_t>(raw.size());
}

auto spelled() -> Flag {
  const Vector<MIDI::Device> roster = MIDI::GET::devices();
  return roster.size() == 2 && MIDI::GET::named(0) == roster[0].name &&
         MIDI::GET::named(1) == roster[1].name && MIDI::GET::named(2).empty() &&
         MIDI::GET::named(MIDI::INPUT::NONE).empty();
}

auto marked(Integer near, Integer far) -> Flag {
  Vector<MIDI::Message> into(SEATS);
  if (
    !poke(far, {0xB1, 0x07, 0x64}) ||
    sent(near, {0x90, 0x3C, 0x40}, into, 2) != 2)
    return false;
  const Flag swapped = into[0].port == 1;
  const MIDI::Message &note = into[swapped ? 1 : 0];
  const MIDI::Message &control = into[swapped ? 0 : 1];
  return matches(note, MIDI::Message::NOTE_ON, 0, 0x3C, 0x40) &&
         note.port == 0 &&
         matches(control, MIDI::Message::CONTROL, 1, 0x07, 0x64) &&
         control.port == 1;
}
}  // namespace

auto named() -> Flag {
  String home, first, other;
  if (!nest(home, first, other)) return false;
  MIDI::BACKEND::home = home;
  MIDI::close();
  Vector<MIDI::Message> into(SEATS);
  Flag ok = MIDI::read(into) == 0 && MIDI::GET::ports() == 2;
  const Integer near = open(first.c_str(), O_WRONLY | O_NONBLOCK);
  const Integer far = open(other.c_str(), O_WRONLY | O_NONBLOCK);
  ok = ok && near >= 0 && far >= 0 && marked(near, far) && spelled();
  ok = ok && MIDI::Message{}.port == MIDI::INPUT::NONE;
  close(near);
  close(far);
  MIDI::close();
  ok = ok && MIDI::GET::named(0).empty();
  unlink(first.c_str());
  unlink(other.c_str());
  rmdir(home.c_str());
  return ok;
}
#else
auto named() -> Flag {
  Vector<MIDI::Message> into(1);
  return MIDI::GET::named(0).empty() && MIDI::read(into) == 0;
}
#endif
