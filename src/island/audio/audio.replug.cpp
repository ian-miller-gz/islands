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

#include <algorithm>
#include <island/audio/audio.hpp>
#include <island/audio/audio.internal.hpp>
#include <common.hpp>
#include <utility>

void AUDIO::poll() {
  if (!SDL_WasInit(SDL_INIT_AUDIO) || SDL_WasInit(SDL_INIT_VIDEO)) return;
  SDL_PumpEvents();
  SDL_FlushEvents(
    SDL_EVENT_AUDIO_DEVICE_ADDED, SDL_EVENT_AUDIO_DEVICE_FORMAT_CHANGED);
}

static auto listed() -> Vector<SDL_AudioDeviceID> {
  Vector<SDL_AudioDeviceID> found;
  for (const auto ask :
       {SDL_GetAudioPlaybackDevices, SDL_GetAudioRecordingDevices}) {
    int count = 0;
    SDL_AudioDeviceID *ids = ask(&count);
    if (ids != nullptr) found.insert(found.end(), ids, ids + count);
    SDL_free(ids);
  }
  std::ranges::sort(found);
  return found;
}

static constexpr Uint64 SOON = 500, SELDOM = 16000;
static Uint64 due = 0, pause = SOON;

void AUDIO::BACKEND::owe() {
  if (::due != 0) return;
  ::due = SDL_GetTicks() + ::pause;
  ::pause = std::min(::pause * 2, ::SELDOM);
}

static auto stranded() -> Flag {
  if (AUDIO::BACKEND::playback == AUDIO::BACKEND::SILENT) return true;
  const String name = AUDIO::OUTPUT::GET::preferred();
  return std::ranges::none_of(
    AUDIO::OUTPUT::GET::devices(),
    [&](const auto &row) { return row.name == name; });
}

static void reopen() {
  if (!stranded() || AUDIO::OUTPUT::GET::devices().empty()) return;
  const auto from = AUDIO::BACKEND::playback;
  if (from != AUDIO::BACKEND::SILENT) SDL_CloseAudioDevice(from);
  AUDIO::BACKEND::open();
  AUDIO::BACKEND::rebind(from, AUDIO::BACKEND::playback);
}

auto AUDIO::replugged() -> Flag {
  static Vector<SDL_AudioDeviceID> roster;
  if (!SDL_WasInit(SDL_INIT_AUDIO)) return false;
  auto now = ::listed();
  const Flag changed = now != roster;
  const Flag again = ::due != 0 && SDL_GetTicks() >= ::due;
  if (!changed && !again) return false;
  if (changed) ::pause = ::SOON;
  ::due = 0;
  roster = std::move(now);
  BACKEND::renew(roster);
  if (again) ::reopen();
  if (::stranded()) BACKEND::owe();
  OUTPUT::rebind();
  INPUT::rebind();
  return true;
}
