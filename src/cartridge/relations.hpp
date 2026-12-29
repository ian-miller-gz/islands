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

namespace RELATIONS {
auto spawn(const String &host, const String &bundle) -> Whole;

auto spawn(const String &host, const String &bundle, const String &input)
  -> Whole;

auto start(const String &host, const String &bundle) -> Status;

auto launch(const String &host, const String &bundle) -> Whole;

void kill(Whole process);

void join(Whole process);

void process();

void close();
}  // namespace RELATIONS

namespace RELATIONS::GET {
auto alive(Whole process) -> Flag;
}  // namespace RELATIONS::GET
