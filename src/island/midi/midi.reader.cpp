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
#include <threads.hpp>
#include <chrono>

namespace {
using Clock = std::chrono::steady_clock;
constexpr Whole BITE = 128;
constexpr Whole TICK = std::chrono::milliseconds{20}.count();
constexpr Whole SCAN =
  std::chrono::nanoseconds{std::chrono::seconds{1}}.count();
Vector<MIDI::Parser> parsers;
Whole seen = 0;
THREADS::Worker worker;

auto now() -> Whole {
  const auto since = Clock::now().time_since_epoch();
  return static_cast<Whole>(
    std::chrono::duration_cast<std::chrono::nanoseconds>(since).count());
}

void seat() {
  seen = MIDI::BACKEND::devices().size();
  parsers.assign(MIDI::BACKEND::ports(), MIDI::Parser{});
  MIDI::READER::publish();
}

void rescan() {
  if (MIDI::BACKEND::devices().size() == seen) return;
  MIDI::BACKEND::close();
  MIDI::BACKEND::listening();
  ::seat();
}

void take(Whole port, Whole stamp) {
  Byte raw[BITE];
  MIDI::Message batch[BITE];
  for (Whole took = BITE; took == BITE;) {
    took = MIDI::BACKEND::take(port, raw, BITE);
    const Whole wrote = MIDI::parse(parsers[port], raw, took, batch);
    for (Whole at = 0; at < wrote; at += 1) {
      batch[at].port = port;
      batch[at].arrived = stamp;
      MIDI::RING::push(batch[at]);
    }
  }
}

void loop(THREADS::Token token) {
  Whole scanned = ::now();
  while (!token.stop_requested()) {
    MIDI::BACKEND::wait(TICK);
    const Whole stamp = ::now();
    if (stamp - scanned >= SCAN) {
      ::rescan();
      scanned = stamp;
    }
    for (Whole port = 0; port < parsers.size(); port += 1) ::take(port, stamp);
  }
}
}  // namespace

void MIDI::READER::start() {
  if (worker.joinable() || !BACKEND::listening()) return;
  ::seat();
  RING::dropped.store(0, std::memory_order_relaxed);
  worker = THREADS::Worker(::loop);
}

void MIDI::READER::stop() {
  if (!worker.joinable()) return;
  worker.request_stop();
  worker.join();
}
