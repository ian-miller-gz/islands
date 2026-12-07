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

using AUDIO::BACKEND::Clip;

Map<AUDIO::Handle, AUDIO::BACKEND::Clip> AUDIO::BACKEND::clips;
Vector<AUDIO::BACKEND::Queued> AUDIO::BACKEND::waiting;

static void SDLCALL refill(void *data, SDL_AudioStream *sdl, int more, int) {
  if (more <= 0) return;
  auto *clip = static_cast<Clip *>(data);
  SDL_PutAudioStreamData(
    sdl, clip->loop.data(), static_cast<int>(clip->loop.size()));
}

void AUDIO::BACKEND::reap() {
  for (auto it = clips.begin(); it != clips.end();)
    if (
      it->second.loop.empty() &&
      SDL_GetAudioStreamQueued(it->second.sdl) <= 0) {
      SDL_DestroyAudioStream(it->second.sdl);
      it = clips.erase(it);
    } else
      ++it;
}

auto AUDIO::BACKEND::arm(
  Handle id, const SDL_AudioSpec &spec, const void *data, int bytes, Flag loop,
  Float gain) -> Flag {
  auto &logger = LOGGER::get(category + "play");
  auto *sdl = SDL_CreateAudioStream(&spec, &spec);
  if (!sdl || !SDL_BindAudioStreams(AUDIO::BACKEND::playback, &sdl, 1)) {
    logger.error("Play refused: %s", SDL_GetError());
    if (sdl) SDL_DestroyAudioStream(sdl);
    return false;
  }
  auto &clip = clips[id];
  clip.sdl = sdl;
  clip.device = playback;
  if (loop) {
    const auto *bytes_at = static_cast<const Uint8 *>(data);
    clip.loop.assign(bytes_at, bytes_at + bytes);
    SDL_SetAudioStreamGetCallback(sdl, refill, &clip);
  }
  if (gain != 1.0f) SDL_SetAudioStreamGain(sdl, gain);
  SDL_PutAudioStreamData(sdl, data, bytes);
  return true;
}

void AUDIO::BACKEND::wake() {
  auto &logger = LOGGER::get(category + "play");
  for (auto &play : waiting)
    if (playback == SILENT)
      logger.error("Play refused: no audio device");
    else
      arm(
        play.id, play.spec, play.bytes.data(),
        static_cast<int>(play.bytes.size()), play.loop, play.gain);
  waiting.clear();
}
