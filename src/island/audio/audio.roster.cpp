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

#include <island/audio/audio.hpp>
#include <island/audio/audio.internal.hpp>
#include <common.hpp>

auto AUDIO::OUTPUT::GET::devices() -> Vector<AUDIO::OUTPUT::Device> {
  Vector<AUDIO::OUTPUT::Device> found;
  if (!SDL_WasInit(SDL_INIT_AUDIO)) return found;
  int count = 0;
  SDL_AudioDeviceID *ids = SDL_GetAudioPlaybackDevices(&count);
  if (ids == nullptr) return found;
  for (int at = 0; at < count; at += 1) {
    const char *name = SDL_GetAudioDeviceName(ids[at]);
    SDL_AudioSpec spec = {};
    int frames = 0;
    if (name == nullptr || !SDL_GetAudioDeviceFormat(ids[at], &spec, &frames))
      continue;
    found.push_back(
      {String(name), static_cast<Whole>(spec.channels),
       static_cast<Whole>(spec.freq)});
  }
  SDL_free(ids);
  return found;
}

auto AUDIO::INPUT::GET::devices() -> Vector<AUDIO::INPUT::Device> {
  Vector<AUDIO::INPUT::Device> found;
  if (!SDL_WasInit(SDL_INIT_AUDIO)) return found;
  int count = 0;
  SDL_AudioDeviceID *ids = SDL_GetAudioRecordingDevices(&count);
  if (ids == nullptr) return found;
  for (int at = 0; at < count; at += 1) {
    const char *name = SDL_GetAudioDeviceName(ids[at]);
    SDL_AudioSpec spec = {};
    int frames = 0;
    if (name == nullptr || !SDL_GetAudioDeviceFormat(ids[at], &spec, &frames))
      continue;
    if (BACKEND::further(name)) continue;
    found.push_back(
      {String(name), BACKEND::native(ids[at]), static_cast<Whole>(spec.freq)});
  }
  SDL_free(ids);
  return found;
}
