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

#include <common.hpp>

namespace ISLAND::RUN {
extern Whole frames;
extern Whole restarts;
extern Flag overlay;
extern Flag threads;
extern Flag latch;
extern Float budget;
extern Float unfocused;
void parse(int count, char **values);
auto dispatch(char **values) -> Status;
void adopt();
void readopt();
void advance();
String report();
}  // namespace ISLAND::RUN

namespace ISLAND::RUN::GET {
auto frame() -> Whole;
}  // namespace ISLAND::RUN::GET
