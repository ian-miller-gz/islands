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

#include <common/types.hpp>
#include <island/midi/midi.hpp>

namespace MIDI::BACKEND {

auto listening() -> Whole;

auto ports() -> Whole;

auto take(Whole port, Byte *into, Whole size) -> Whole;

void wait(Whole span);

void close();

auto named(Whole port) -> String;

auto devices() -> Vector<Device>;

auto outlet(const String &node, Whole &outlet) -> Flag;

auto put(Whole outlet, const Byte *from, Whole size) -> Whole;

void shut(Whole outlet);

void shut();

void rehome(const String &path);

}  // namespace MIDI::BACKEND
