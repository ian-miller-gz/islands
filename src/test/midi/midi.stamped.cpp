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
#include <island/midi/backend/selection.hpp>
#include <iostream>
#include "midi.internal.hpp"

#if SR_MIDI_BACKEND == SR_ALSA
#include <island/midi/midi.internal.hpp>
#include <island/midi/backend/alsa/ports.internal.hpp>
#include <fcntl.h>
#include <thread>
#include <unistd.h>

namespace {
constexpr std::chrono::milliseconds GAP{100};
constexpr std::chrono::milliseconds SLACK{50};

auto spaced(Integer node, Whole *written) -> Flag {
  Flag ok = true;
  for (Whole at = 0; at < NOTES; at += 1) {
    if (at) std::this_thread::sleep_for(GAP);
    written[at] = ::now();
    ok = ok && ::strike(node, PITCH + at);
  }
  return ok;
}

auto timed(const Vector<MIDI::Message> &into, const Whole *written) -> Flag {
  const Whole read = ::now();
  const Whole least =
    static_cast<Whole>(std::chrono::nanoseconds{GAP - SLACK}.count());
  Flag ok = true;
  for (Whole at = 0; at < NOTES; at += 1) {
    const Whole arrived = into[at].arrived;
    ok = ok && into[at].first == PITCH + at && arrived >= written[at] &&
         arrived <= read;
    ok = ok && (!at || arrived - into[at - 1].arrived >= least);
  }
  return ok;
}

auto handed(const Vector<MIDI::Message> &into) -> Flag {
  MIDI::Message got[NOTES];
  Flag ok =
    MIDI::drain(got, 1) == 1 && drained(got + 1, NOTES - 1) == NOTES - 1;
  for (Whole at = 0; at < NOTES; at += 1)
    ok = ok && got[at].first == into[at].first &&
         got[at].arrived == into[at].arrived;
  return ok;
}

auto overrun(Integer node) -> Flag {
  MIDI::Message got;
  for (Whole at = 0; at <= MIDI::RING::ROOM; at += 1)
    if (!::strike(node, PITCH) || drained(&got, 1) != 1) return false;
  return MIDI::GET::dropped() == 1;
}
}  // namespace

auto stamped() -> Flag {
  String home, first, other;
  if (!nest(home, first, other)) return false;
  MIDI::BACKEND::home = home;
  MIDI::close();
  Vector<MIDI::Message> into(NOTES);
  Flag ok = MIDI::read(into) == 0 && MIDI::drain(into.data(), 1) == 0;
  const Integer near = open(first.c_str(), O_WRONLY | O_NONBLOCK);
  Whole written[NOTES];
  ok = ok && near >= 0 && ::spaced(near, written);
  ok = ok && settled(into, NOTES) == NOTES && ::timed(into, written);
  ok = ok && ::handed(into) && ::overrun(near);
  close(near);
  MIDI::close();
  unlink(first.c_str());
  unlink(other.c_str());
  rmdir(home.c_str());
  return ok;
}
#else
auto stamped() -> Flag {
  std::cout << "stamped: unsupported (SR_MIDI_BACKEND: SR_NONE)" << std::endl;
  Vector<MIDI::Message> into(1);
  return MIDI::read(into) == 0 && MIDI::drain(into.data(), 1) == 0;
}
#endif
