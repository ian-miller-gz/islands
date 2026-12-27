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
#include <test/gui/gui.internal.hpp>

namespace RUN {

auto open(STRING::Hot mode, STRING::Hot layout, STRING::Hot id) -> Status;

auto sheet() -> GUI::Handle;

void turn(STRING::Hot id, Float x, Float y);

void look(STRING::Hot name);

void press(
  INPUT::KEYS::Action action, Flag shift = false, Flag control = false);

void strike(Whole letter, Flag alt = false);

auto spot(Float letters) -> GUI::Position;

void over(Float letters, Flag down);

void click(Float letters);

void twice(STRING::Hot name, Float at);
void twice(STRING::Hot name, Float first, Float second);

void rest();

void write(STRING::Hot text);

}  // namespace RUN
