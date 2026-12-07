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
#include <island/midi/midi.internal.hpp>
#include <common.hpp>

MIDI::Ring MIDI::RING::frame;
MIDI::Ring MIDI::RING::live;
THREADS::Shared<Flag> MIDI::RING::armed = false;
THREADS::Shared<Whole> MIDI::RING::dropped = 0;

namespace {
void put(MIDI::Ring &ring, const MIDI::Message &message) {
  const Whole head = ring.head.load(std::memory_order_relaxed);
  const Whole tail = ring.tail.load(std::memory_order_acquire);
  if (head - tail == MIDI::RING::ROOM) {
    MIDI::RING::dropped.fetch_add(1, std::memory_order_relaxed);
    return;
  }
  ring.slots[head % MIDI::RING::ROOM] = message;
  ring.head.store(head + 1, std::memory_order_release);
}
}  // namespace

void MIDI::RING::push(const Message &message) {
  ::put(frame, message);
  if (armed.load(std::memory_order_acquire)) ::put(live, message);
}

auto MIDI::RING::pop(Ring &ring, Message *into, Whole room) -> Whole {
  const Whole tail = ring.tail.load(std::memory_order_relaxed);
  const Whole ready = ring.head.load(std::memory_order_acquire) - tail;
  const Whole count = ready < room ? ready : room;
  for (Whole at = 0; at < count; at += 1)
    into[at] = ring.slots[(tail + at) % ROOM];
  ring.tail.store(tail + count, std::memory_order_release);
  return count;
}

void MIDI::RING::clear(Ring &ring) {
  const Whole head = ring.head.load(std::memory_order_acquire);
  ring.tail.store(head, std::memory_order_release);
}
