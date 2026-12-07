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
#include <island/midi.hpp>
#include <chrono>

auto check(const char *name, Flag ok) -> Status;

auto plain() -> Flag;
auto running() -> Flag;
auto lone() -> Flag;
auto interrupted() -> Flag;
auto skipped() -> Flag;
auto split() -> Flag;

auto heard() -> Flag;
auto spoken() -> Flag;
auto named() -> Flag;
auto stamped() -> Flag;

constexpr std::chrono::milliseconds SETTLE{1000};
auto settled(Vector<MIDI::Message> &into, Whole count) -> Whole;
constexpr Whole NOTES = 3;
constexpr Whole PITCH = 0x3C;
auto now() -> Whole;
auto strike(Integer node, Whole pitch) -> Flag;
auto drained(MIDI::Message *into, Whole count) -> Whole;

auto matches(
  const MIDI::Message &message, Whole kind, Whole channel, Whole first,
  Whole second) -> Flag;
auto sent(
  Integer port, const Vector<Whole> &tape, Vector<MIDI::Message> &into,
  Whole count) -> Whole;
auto nest(String &home, String &first, String &other) -> Flag;
