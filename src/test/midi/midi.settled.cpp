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
#include "midi.internal.hpp"
#include <algorithm>
#include <thread>

namespace {
using Clock = std::chrono::steady_clock;
constexpr std::chrono::milliseconds PAUSE{1};
}  // namespace

auto now() -> Whole {
  const auto since = Clock::now().time_since_epoch();
  return static_cast<Whole>(
    std::chrono::duration_cast<std::chrono::nanoseconds>(since).count());
}

auto settled(Vector<MIDI::Message> &into, Whole count) -> Whole {
  const auto end = Clock::now() + SETTLE;
  Vector<MIDI::Message> some;
  Whole got = 0;
  while (got < count && got < into.size() && Clock::now() < end) {
    some.resize(into.size() - got);
    const Whole took = MIDI::read(some);
    std::copy_n(some.begin(), took, into.begin() + got);
    got += took;
    if (!took) std::this_thread::sleep_for(PAUSE);
  }
  return got;
}

auto drained(MIDI::Message *into, Whole count) -> Whole {
  const auto end = Clock::now() + SETTLE;
  Whole got = 0;
  while (got < count && Clock::now() < end) {
    const Whole took = MIDI::drain(into + got, count - got);
    got += took;
    if (!took) std::this_thread::sleep_for(PAUSE);
  }
  return got;
}

#if SR_MIDI_BACKEND == SR_ALSA
#include <unistd.h>

namespace {
constexpr Byte VELOCITY = 0x40;
constexpr Byte STRIKE = static_cast<Byte>(MIDI::Message::NOTE_ON);
}  // namespace

auto strike(Integer node, Whole pitch) -> Flag {
  const Byte raw[] = {STRIKE, static_cast<Byte>(pitch), VELOCITY};
  return write(node, raw, sizeof raw) == static_cast<ssize_t>(sizeof raw);
}
#endif
