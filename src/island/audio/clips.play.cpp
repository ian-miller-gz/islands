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
#include <island/audio/audio.hpp>
#include <island/audio/audio.internal.hpp>
#include <island/audio/clips.internal.hpp>
#include <common.hpp>
#include <logger.hpp>
static const String category = "~/island/audio::";

static AUDIO::Handle latest = AUDIO::NONE;

static auto submit(
  const SDL_AudioSpec &spec, const void *data, int bytes, Flag loop)
  -> AUDIO::Handle {
  const AUDIO::Handle id = ++latest;
  if (AUDIO::BACKEND::playback == AUDIO::BACKEND::SILENT) {
    const auto *bytes_at = static_cast<const Uint8 *>(data);
    AUDIO::BACKEND::waiting.push_back(
      {id, spec, Vector<Uint8>(bytes_at, bytes_at + bytes), loop, 1.0f});
    return id;
  }
  AUDIO::BACKEND::reap();
  return AUDIO::BACKEND::arm(id, spec, data, bytes, loop, 1.0f) ? id
                                                                : AUDIO::NONE;
}

auto AUDIO::play(const String &path, Flag loop) -> Handle {
  auto &logger = LOGGER::get(category + "play");
  SDL_AudioSpec spec;
  Uint32 size = 0;
  Uint8 *buffer = nullptr;
  if (!SDL_LoadWAV(path.c_str(), &spec, &buffer, &size)) {
    logger.error("Error loading WAV: %s", SDL_GetError());
    return NONE;
  }
  const Handle clip = submit(spec, buffer, static_cast<int>(size), loop);
  SDL_free(buffer);
  return clip;
}

auto AUDIO::play(
  const Vector<Sample> &samples, Whole rate, Whole channels, Flag loop)
  -> Handle {
  auto &logger = LOGGER::get(category + "play");
  if (!rate || !channels || samples.empty()) {
    logger.error(
      "Play refused: %s",
      !rate || !channels ? "zero in the spec" : "empty buffer");
    return NONE;
  }
  SDL_AudioSpec spec = {
    .format = SDL_AUDIO_S16LE,
    .channels = static_cast<int>(channels),
    .freq = static_cast<int>(rate)};
  return submit(
    spec, samples.data(), static_cast<int>(samples.size() * sizeof(Sample)),
    loop);
}
