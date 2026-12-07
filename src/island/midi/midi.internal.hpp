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
#pragma once

#include <island/midi/midi.hpp>
#include <threads/shared.hpp>

namespace MIDI {

struct Parser {
  Whole status = 0;
  Whole first = 0;
  Flag gathering = false;
};

auto parse(Parser &parser, const Byte *from, Whole count, Message *into)
  -> Whole;

}  // namespace MIDI

namespace MIDI::RING {
constexpr Whole ROOM = 256;
}  // namespace MIDI::RING

namespace MIDI {
struct Ring {
  Message slots[RING::ROOM];
  THREADS::Shared<Whole> head = 0;
  THREADS::Shared<Whole> tail = 0;
};
}  // namespace MIDI

namespace MIDI::RING {
extern Ring frame;
extern Ring live;
extern THREADS::Shared<Flag> armed;
extern THREADS::Shared<Whole> dropped;
void push(const Message &message);
auto pop(Ring &ring, Message *into, Whole room) -> Whole;
void clear(Ring &ring);
}  // namespace MIDI::RING

namespace MIDI::READER {
void start();
void stop();
void publish();
}  // namespace MIDI::READER
