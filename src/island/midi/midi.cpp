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
void sweep() {
  MIDI::READER::stop();
  MIDI::BACKEND::close();
  MIDI::RING::clear(MIDI::RING::frame);
  MIDI::READER::publish();
}
}  // namespace

auto MIDI::read(Vector<Message> &into) -> Whole {
  if (into.empty()) return 0;
  READER::start();
  return RING::pop(RING::frame, into.data(), into.size());
}

auto MIDI::drain(Message *into, Whole room) -> Whole {
  if (!RING::armed.load(std::memory_order_relaxed))
    RING::armed.store(true, std::memory_order_release);
  return RING::pop(RING::live, into, room);
}

void MIDI::close() {
  ::sweep();
  OUTPUT::remove();
}

auto MIDI::GET::dropped() -> Whole {
  return RING::dropped.load(std::memory_order_relaxed);
}

void MIDI::home(const String &path) {
  ::sweep();
  BACKEND::rehome(path);
}
