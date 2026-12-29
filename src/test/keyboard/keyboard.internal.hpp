#pragma region COPYRIGHT
/* ===========================================================================
 * (C) Copyright 2025 - Islands-Engine - Ian Miller, Intermodal Software LLC *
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

#include <common.hpp>
#include <island/input.hpp>

namespace KEYBOARD {

constexpr INPUT::Chord CONTROL = {true, false, false};
constexpr INPUT::Chord SHIFT = {false, true, false};
constexpr INPUT::Chord ALT = {false, false, true};
constexpr INPUT::Chord BOTH = {true, false, true};

struct Stroke {
  Whole place = 0;
  Whole bears = 0;
  INPUT::Chord chord = {};
  Whole writes = 0;
};

void windows(Flag on);

void begin();

void strike(const Stroke &stroke);
void hold(const Stroke &stroke);
void lift(const Stroke &stroke);

void third(const Stroke &stroke);

void enter(INPUT::Chord chord, Flag pad);

void press(INPUT::Chord chord);
void turn(INPUT::Chord chord);

auto heard() -> Vector<INPUT::KEYS::Event>;

auto entered() -> Status;
auto pointed() -> Status;

auto menued(INPUT::Chord chord) -> Flag;

auto apart() -> Status;

auto check(STRING::Hot name, Flag right) -> Status;

auto same(const INPUT::Chord &one, const INPUT::Chord &other) -> Flag;

auto chorded(Whole code, INPUT::Chord chord) -> Flag;
auto typed(Whole sign) -> Flag;

}  // namespace KEYBOARD
