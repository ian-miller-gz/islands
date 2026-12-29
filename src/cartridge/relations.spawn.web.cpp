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
#include <cartridge/relations.internal.hpp>

static constexpr Status REFUSED = 1;

auto RELATIONS::spawn(const String &, const String &) -> Whole { return 0; }

auto RELATIONS::spawn(const String &, const String &, const String &) -> Whole {
  return 0;
}

auto RELATIONS::start(const String &, const String &) -> Status {
  return REFUSED;
}

auto RELATIONS::launch(const String &, const String &) -> Whole { return 0; }

void RELATIONS::SPAWN::end(Whole) {}

void RELATIONS::SPAWN::reap(Whole) {}

Flag RELATIONS::SPAWN::ended(Whole) { return true; }
