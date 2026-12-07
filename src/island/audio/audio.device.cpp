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
#include <SDL3/SDL_hints.h>

#include <island/audio/audio.hpp>
#include <island/audio/audio.internal.hpp>
#include <common.hpp>
#include <logger.hpp>
#include <string>
static const String category = "~/island/audio::";

static constexpr STRING::Hot ABSENT = "none";

static Whole asked = AUDIO::UNSTATED;
static AUDIO::Report given;

static void hint() {
  if (::asked == AUDIO::UNSTATED) {
    SDL_ResetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES);
    return;
  }
  SDL_SetHint(
    SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, std::to_string(::asked).c_str());
}

static auto query(AUDIO::BACKEND::Device device) -> AUDIO::Report {
  SDL_AudioSpec spec = {};
  int frames = 0;
  if (
    device == AUDIO::BACKEND::SILENT ||
    !SDL_GetAudioDeviceFormat(device, &spec, &frames))
    return {};
  const char *driver = SDL_GetCurrentAudioDriver();
  return {
    driver == nullptr ? String() : String(driver),
    static_cast<Whole>(spec.freq), ::asked, static_cast<Whole>(frames)};
}

auto AUDIO::BACKEND::open() -> Status {
  auto &logger = LOGGER::get(category + "open");
  ::hint();
  playback = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
  ::given = ::query(playback);
  if (playback == SILENT) {
    logger.warn("Failed to open audio device: %s", SDL_GetError());
    return 1;
  }
  const String stated = ::given.asked == UNSTATED
                          ? String(::ABSENT)
                          : std::to_string(::given.asked);
  logger.info(
    "device %s rate %zu asked %s granted %zu", ::given.driver.c_str(),
    ::given.rate, stated.c_str(), ::given.granted);
  return 0;
}

auto AUDIO::GET::report() -> Report { return ::given; }

auto AUDIO::buffer(Whole frames) -> Status {
  ::asked = frames;
  ::hint();
  if (!SDL_WasInit(SDL_INIT_AUDIO)) return 0;
  const auto standing = BACKEND::sounded;
  const auto from = BACKEND::playback;
  BACKEND::quiet();
  if (from != BACKEND::SILENT) SDL_CloseAudioDevice(from);
  Status status = BACKEND::open();
  status |= OUTPUT::rebind(from, BACKEND::playback);
  status |= BACKEND::rebind(from, BACKEND::playback);
  for (const auto &[name, was] : standing) {
    const auto now = BACKEND::sounding(name);
    status |= now == BACKEND::SILENT ? 1 : OUTPUT::rebind(was, now);
  }
  return status;
}
