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
#include <test/gui/gui.internal.hpp>

namespace TITLED {

struct Verbs {
  Whole carried = 0, loosed = 0, shrunk = 0, closed = 0;
  Flag swollen = false, covering = false;
};

extern Verbs verbs;

constexpr GUI::Position STRIP = {400.0f, 4.0f};
constexpr GUI::Position LOW = {60.0f, 230.0f};
constexpr GUI::Position LEAVE = {584.0f, 40.0f};

void fold();

void rest(GUI::Position at);

void click(GUI::Position at);

auto hidden() -> Status;

auto covered() -> Status;

auto hinted() -> Status;

auto ringed() -> Status;

}  // namespace TITLED
