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

static constexpr Char COMMA = ',';

static const AUDIO::System KNOWN[] = {
  {"pipewire", "PipeWire"},   {"pulseaudio", "PulseAudio"},
  {"alsa", "ALSA"},           {"jack", "JACK"},
  {"wasapi", "WASAPI"},       {"directsound", "DirectSound"},
  {"coreaudio", "Core Audio"}};

static String stated;

static auto compiled(const String &name) -> Flag {
  for (int at = 0; at < SDL_GetNumAudioDrivers(); at += 1)
    if (name == SDL_GetAudioDriver(at)) return true;
  return false;
}

static auto labelled(const String &name) -> AUDIO::System {
  for (const auto &known : ::KNOWN)
    if (known.name == name) return known;
  return {name, name};
}

auto AUDIO::BACKEND::changeable() -> Flag {
  return SDL_GetVersion() >= SDL_VERSIONNUM(3, 3, 7);
}

auto AUDIO::BACKEND::runs(const String &name) -> Flag {
  const char *driver = SDL_GetCurrentAudioDriver();
  return driver != nullptr && name == driver;
}

void AUDIO::BACKEND::observe() {
  const char *set = SDL_GetHint(SDL_HINT_AUDIO_DRIVER);
  ::stated = set == nullptr ? String() : String(set);
}

auto AUDIO::GET::label(const String &name) -> String {
  return ::labelled(name).label;
}

auto AUDIO::GET::systems() -> Vector<System> {
  Vector<System> found;
  if (!BACKEND::changeable()) return found;
  if (!::stated.empty()) {
    for (const String &name : STRING::split(::stated, ::COMMA))
      if (::compiled(name)) found.push_back(::labelled(name));
    return found;
  }
  for (const auto &known : ::KNOWN)
    if (
      ::compiled(known.name) &&
      (BACKEND::runs(known.name) || BACKEND::answers(known.name)))
      found.push_back(known);
  return found;
}
