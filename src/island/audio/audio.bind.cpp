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
#include <SDL3/SDL.h>

#include <island/audio/audio.internal.hpp>
#include <common.hpp>

auto AUDIO::BACKEND::stream(const SDL_AudioSpec &spec) -> SDL_AudioStream * {
  auto *made = SDL_CreateAudioStream(&spec, &spec);
  if (made)
    SDL_SetBooleanProperty(
      SDL_GetAudioStreamProperties(made),
      SDL_PROP_AUDIOSTREAM_AUTO_CLEANUP_BOOLEAN, false);
  return made;
}

auto AUDIO::BACKEND::bind(Whole rate, Whole channels, Device onto)
  -> SDL_AudioStream * {
  SDL_AudioSpec spec = {
    .format = SDL_AUDIO_S16LE,
    .channels = static_cast<int>(channels),
    .freq = static_cast<int>(rate)};
  auto *made = stream(spec);
  if (made && SDL_BindAudioStreams(onto, &made, 1)) return made;
  if (made) SDL_DestroyAudioStream(made);
  return nullptr;
}
