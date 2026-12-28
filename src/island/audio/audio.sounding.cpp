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
#include <logger.hpp>
static const String category = "~/island/audio::";

Map<String, AUDIO::BACKEND::Device> AUDIO::BACKEND::sounded;

static Map<String, AUDIO::BACKEND::Device> origins;

static auto played(const String &name) -> AUDIO::BACKEND::Device {
  int count = 0;
  SDL_AudioDeviceID *ids = SDL_GetAudioPlaybackDevices(&count);
  auto found = AUDIO::BACKEND::SILENT;
  for (int at = 0; ids != nullptr && at < count; at += 1) {
    const char *spelled = SDL_GetAudioDeviceName(ids[at]);
    if (spelled != nullptr && name == spelled) {
      found = ids[at];
      break;
    }
  }
  SDL_free(ids);
  return found;
}

auto AUDIO::BACKEND::sounding(const String &name) -> Device {
  if (name.empty()) return playback;
  const auto standing = sounded.find(name);
  if (standing != sounded.end()) return standing->second;
  auto &logger = LOGGER::get(category + "sounding");
  if (!SDL_WasInit(SDL_INIT_AUDIO)) return SILENT;
  const Device want = ::played(name);
  if (want == SILENT) {
    logger.warn("No playback device named %s", name.c_str());
    return SILENT;
  }
  const Device stood = open(want, "sounding");
  if (stood == SILENT) {
    logger.warn("Failed to open playback device: %s", SDL_GetError());
    owe();
    return SILENT;
  }
  sounded[name] = stood;
  ::origins[name] = want;
  return stood;
}

void AUDIO::BACKEND::renew(const Vector<Device> &roster) {
  std::erase_if(sounded, [&](const auto &row) {
    const auto &[name, device] = row;
    if (std::ranges::contains(roster, ::origins[name])) return false;
    SDL_CloseAudioDevice(device);
    return true;
  });
  relisten(roster);
}

void AUDIO::BACKEND::quiet() {
  for (auto &[name, device] : sounded) SDL_CloseAudioDevice(device);
  sounded.clear();
}

auto AUDIO::OUTPUT::GET::preferred() -> String {
  if (BACKEND::playback == BACKEND::SILENT) return {};
  const char *name = SDL_GetAudioDeviceName(BACKEND::playback);
  return name == nullptr ? String() : String(name);
}
