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
#include <algorithm>
#include "reed.internal.hpp"

namespace {
constexpr Whole STATED = 9;

auto unstated(const AUDIO::PLUGIN::Event &event) -> Flag {
  return event.channel == AUDIO::PLUGIN::Event::NONE;
}

auto stated(BOUNCE::Tape tape) -> BOUNCE::Tape {
  for (auto &event : tape.events) event.channel = STATED;
  return tape;
}
}  // namespace

auto REED::channelled(
  const AUDIO::PLUGIN::Plug &surface, const BOUNCE::Tape &proof) -> Flag {
  return unstated({}) && std::ranges::all_of(proof.events, unstated) &&
         BOUNCE::render(surface, stated(proof)) ==
           BOUNCE::render(surface, proof);
}
