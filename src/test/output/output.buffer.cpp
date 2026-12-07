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
#include <SDL3/SDL.h>
#include "output.internal.hpp"

constexpr Whole STATED = 256;
constexpr Uint32 PAUSE = 200;

static auto drains(Whole stream) -> Flag {
  const Whole before = AUDIO::GET::queued(stream);
  SDL_Delay(PAUSE);
  return AUDIO::GET::queued(stream) < before;
}

static auto stated() -> Flag {
  const AUDIO::Report report = AUDIO::GET::report();
  return report.asked == STATED && report.granted == STATED &&
         report.driver == DUMMY;
}

auto buffered() -> Flag {
  const AUDIO::Report first = AUDIO::GET::report();
  Flag ok = first.asked == AUDIO::UNSTATED && first.driver == DUMMY &&
            first.granted > 0;
  const Whole stream = AUDIO::OUTPUT::create(RATE, STEREO);
  AUDIO::OUTPUT::feed(stream, Vector<AUDIO::Sample>(SECOND * STEREO));
  ok = ok && AUDIO::buffer(STATED) == 0 && stated() && drains(stream);
  ok = ok && AUDIO::buffer(AUDIO::UNSTATED) == 0 &&
       AUDIO::GET::report().asked == AUDIO::UNSTATED && drains(stream);
  AUDIO::OUTPUT::remove(stream);
  return ok;
}
