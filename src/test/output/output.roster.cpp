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
#include "output.internal.hpp"

auto named() -> Flag {
  const Vector<AUDIO::OUTPUT::Device> roster = AUDIO::OUTPUT::GET::devices();
  const Whole fallback = AUDIO::OUTPUT::create(RATE, STEREO, "");
  Flag ok =
    fallback != AUDIO::OUTPUT::NONE &&
    AUDIO::OUTPUT::create(RATE, STEREO, "nowhere") == AUDIO::OUTPUT::NONE;
  AUDIO::OUTPUT::remove(fallback);
  if (roster.empty()) return ok;
  const Whole fed = AUDIO::OUTPUT::create(RATE, STEREO, roster[0].name);
  ok = ok && fed != AUDIO::OUTPUT::NONE && !roster[0].name.empty();
  AUDIO::OUTPUT::remove(fed);
  return ok;
}

auto preferred() -> Flag {
  const Vector<AUDIO::OUTPUT::Device> roster = AUDIO::OUTPUT::GET::devices();
  const String name = AUDIO::OUTPUT::GET::preferred();
  if (roster.empty()) return true;
  for (const AUDIO::OUTPUT::Device &device : roster)
    if (device.name == name) return !name.empty();
  return false;
}
