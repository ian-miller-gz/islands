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
#include <island/midi/midi.hpp>
#include <island/midi/midi.internal.hpp>
#include <island/midi/backend/ports.hpp>
#include <common.hpp>

namespace {
constexpr Whole PAIR = 2;

struct Roster {
  Whole count = 0;
  Vector<String> names;
};

Roster rosters[PAIR];
THREADS::Shared<Whole> shown = 0;
}  // namespace

void MIDI::READER::publish() {
  const Whole back = (shown.load(std::memory_order_relaxed) + 1) % PAIR;
  Roster &roster = rosters[back];
  roster.count = BACKEND::ports();
  roster.names.resize(roster.count);
  for (Whole port = 0; port < roster.count; port += 1)
    roster.names[port] = BACKEND::named(port);
  shown.store(back, std::memory_order_release);
}

auto MIDI::GET::ports() -> Whole {
  return rosters[shown.load(std::memory_order_acquire)].count;
}

auto MIDI::GET::named(Whole port) -> String {
  const Roster &roster = rosters[shown.load(std::memory_order_acquire)];
  return port < roster.count ? roster.names[port] : String{};
}
