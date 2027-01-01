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
#include <SDL3/SDL_hints.h>

#include <island/audio/audio.hpp>
#include <island/audio/audio.internal.hpp>
#include <common.hpp>
#include <logger.hpp>
#include <string>
static const String category = "~/island/audio::";

AUDIO::BACKEND::Device AUDIO::BACKEND::playback = AUDIO::BACKEND::SILENT;

static constexpr STRING::Hot INCLUDED = "1";

void AUDIO::initialize() {
  auto &logger = LOGGER::get(category + "initialize");
  SDL_SetHint(SDL_HINT_AUDIO_INCLUDE_MONITORS, ::INCLUDED);
  BACKEND::observe();
  if (BACKEND::guarded())
    SDL_SetHint(SDL_HINT_THREAD_FORCE_REALTIME_TIME_CRITICAL, ::INCLUDED);
  if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
    logger.warn("Failed to open audio device: %s", SDL_GetError());
    BACKEND::wake();
    return;
  }
  BACKEND::open();
  BACKEND::wake();
}

static constexpr STRING::Hot FIRST = "ISLANDS_AUDIO_RECORDING_FIRST";

auto AUDIO::BACKEND::shifts() -> Flag {
  return runs("pipewire") || runs("pulseaudio");
}

void AUDIO::BACKEND::begin(Whole first) {
  SDL_SetHint(::FIRST, std::to_string(first).c_str());
}

auto AUDIO::BACKEND::lanes(Device device) -> Whole {
  SDL_AudioSpec spec = {};
  return SDL_GetAudioDeviceFormat(device, &spec, nullptr)
           ? static_cast<Whole>(spec.channels)
           : 0;
}

auto AUDIO::BACKEND::open(Device want, const char *purpose)
  -> AUDIO::BACKEND::Device {
  SDL_AudioSpec spec = {};
  int frames = 0;
  const Flag told = SDL_GetAudioDeviceFormat(want, &spec, &frames);
  if (!told || spec.channels <= static_cast<int>(LANES)) {
    const auto native = SDL_OpenAudioDevice(want, nullptr);
    if (native != AUDIO::BACKEND::SILENT || !told) return native;
  }
  static constexpr int WIDTHS[] = {8, 2};
  for (const int width : WIDTHS) {
    if (spec.channels <= width) continue;
    SDL_AudioSpec narrowed = {SDL_AUDIO_S16LE, width, spec.freq};
    const auto opened = SDL_OpenAudioDevice(want, &narrowed);
    if (opened == AUDIO::BACKEND::SILENT) continue;
    LOGGER::get(category + purpose)
      .warn(
        "Device opened at %d of its %d lanes: the system takes no wider", width,
        spec.channels);
    return opened;
  }
  return AUDIO::BACKEND::SILENT;
}
