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
#include <island/audio/audio.hpp>
#include <island/audio/output.internal.hpp>
#include <common.hpp>

void AUDIO::OUTPUT::feed(Handle stream, const Vector<Sample> &samples) {
  const auto *live = at(stream);
  if (!live) return;
  if (SDL_GetAudioStreamDevice(live->sdl) == BACKEND::SILENT) return;
  SDL_PutAudioStreamData(
    live->sdl, samples.data(),
    static_cast<int>(samples.size() * sizeof(Sample)));
}

void AUDIO::OUTPUT::volume(Handle stream, Float gain) {
  const auto *live = at(stream);
  if (live) SDL_SetAudioStreamGain(live->sdl, gain);
}

void AUDIO::OUTPUT::stop(Handle stream) {
  const auto *live = at(stream);
  if (live) SDL_ClearAudioStream(live->sdl);
}

auto AUDIO::GET::queued(Handle stream) -> Whole {
  const auto *live = AUDIO::OUTPUT::at(stream);
  if (!live) return 0;
  const auto bytes = SDL_GetAudioStreamQueued(live->sdl);
  if (bytes <= 0) return 0;
  return static_cast<Whole>(bytes) /
         static_cast<Whole>(sizeof(Sample) * live->channels);
}
