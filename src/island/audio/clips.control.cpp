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

using AUDIO::BACKEND::clips;
using AUDIO::BACKEND::waiting;

void AUDIO::volume(Handle clip, Float gain) {
  const auto found = clips.find(clip);
  if (found != clips.end()) {
    SDL_SetAudioStreamGain(found->second.sdl, gain);
    return;
  }
  for (auto &play : waiting)
    if (play.id == clip) {
      play.gain = gain;
      return;
    }
}

void AUDIO::stop(Handle clip) {
  const auto found = clips.find(clip);
  if (found != clips.end()) {
    SDL_DestroyAudioStream(found->second.sdl);
    clips.erase(found);
    return;
  }
  for (auto it = waiting.begin(); it != waiting.end(); ++it)
    if (it->id == clip) {
      waiting.erase(it);
      return;
    }
}

void AUDIO::stop() {
  for (auto &[clip, live] : clips) SDL_DestroyAudioStream(live.sdl);
  clips.clear();
  waiting.clear();
}

auto AUDIO::BACKEND::live() -> Whole {
  return static_cast<Whole>(clips.size());
}

auto AUDIO::BACKEND::pending() -> Whole {
  return static_cast<Whole>(waiting.size());
}

auto AUDIO::BACKEND::backlog(Handle clip) -> long {
  const auto found = clips.find(clip);
  if (found == clips.end()) return -1;
  return static_cast<long>(SDL_GetAudioStreamQueued(found->second.sdl));
}

auto AUDIO::BACKEND::rebind(Device from, Device to) -> Status {
  Status status = 0;
  for (auto &[id, clip] : clips) {
    if (clip.device != from) continue;
    clip.device = to;
    if (to != SILENT && !SDL_BindAudioStream(to, clip.sdl)) status = 1;
  }
  return status;
}
