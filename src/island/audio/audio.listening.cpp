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
#include <string>
static const String category = "~/island/audio::";

static Map<String, AUDIO::BACKEND::Device> heard;
static Map<String, AUDIO::BACKEND::Device> origins;
static Map<AUDIO::BACKEND::Device, Whole> widths;

static auto resolved(const String &name) -> AUDIO::BACKEND::Device {
  if (name.empty()) return SDL_AUDIO_DEVICE_DEFAULT_RECORDING;
  int count = 0;
  SDL_AudioDeviceID *ids = SDL_GetAudioRecordingDevices(&count);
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

auto AUDIO::BACKEND::listening() -> Device { return listening(""); }

auto AUDIO::BACKEND::native(Device device) -> Whole {
  const Whole now = lanes(device);
  if (device == SDL_AUDIO_DEVICE_DEFAULT_RECORDING) return now;
  Whole &most = ::widths[device];
  return most = std::max(most, now);
}

static constexpr Char MARK = '\x1f';

auto AUDIO::BACKEND::banked(const String &name, Whole first) -> String {
  if (first < LANES) return name;
  return name + ::MARK + std::to_string(first - first % LANES + 1);
}

auto AUDIO::BACKEND::further(const String &name) -> Flag {
  return name.contains(::MARK);
}

auto AUDIO::BACKEND::listening(const String &name) -> Device {
  const auto standing = ::heard.find(name);
  if (standing != ::heard.end()) return standing->second;
  auto &logger = LOGGER::get(category + "listening");
  if (!SDL_WasInit(SDL_INIT_AUDIO)) return SILENT;
  const Device want = ::resolved(name);
  if (want == SILENT) {
    logger.warn("No recording device named %s", name.c_str());
    return SILENT;
  }
  native(want);
  const Device stood = open(want, "listening");
  if (stood == SILENT) {
    logger.warn("Failed to open recording device: %s", SDL_GetError());
    if (!name.empty()) owe();
    return SILENT;
  }
  ::heard[name] = stood;
  ::origins[name] = want;
  return stood;
}

void AUDIO::BACKEND::relisten(const Vector<Device> &roster) {
  std::erase_if(::heard, [&](const auto &row) {
    const auto &[name, device] = row;
    if (name.empty() || std::ranges::contains(roster, ::origins[name]))
      return false;
    SDL_CloseAudioDevice(device);
    return true;
  });
}

auto AUDIO::BACKEND::recorders() -> Whole { return ::heard.size(); }

void AUDIO::BACKEND::close(const String &name) {
  const auto standing = ::heard.find(name);
  if (standing == ::heard.end()) return;
  SDL_CloseAudioDevice(standing->second);
  ::heard.erase(standing);
}

void AUDIO::BACKEND::close() {
  for (auto &[name, device] : ::heard) SDL_CloseAudioDevice(device);
  ::heard.clear();
}
