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

#include <algorithm>
#include <island/audio/audio.hpp>
#include <island/audio/audio.internal.hpp>
#include <common.hpp>
#include <logger.hpp>
static const String category = "~/island/audio::";

static String chosen;

static void pin() {
  if (::chosen.empty())
    SDL_ResetHint(SDL_HINT_AUDIO_DRIVER);
  else
    SDL_SetHintWithPriority(
      SDL_HINT_AUDIO_DRIVER, ::chosen.c_str(), SDL_HINT_OVERRIDE);
}

static auto enter(const String &name) -> Status {
  ::chosen = name;
  ::pin();
  if (SDL_InitSubSystem(SDL_INIT_AUDIO)) return AUDIO::BACKEND::open();
  LOGGER::get(category + "choose")
    .warn("Audio system did not start: %s", SDL_GetError());
  return 1;
}

static auto offered(const String &name) -> Flag {
  if (name.empty()) return true;
  const auto systems = AUDIO::GET::systems();
  return std::ranges::contains(systems, name, &AUDIO::System::name);
}

static auto cross(const String &name) -> Status {
  const String kept = ::chosen;
  const auto from = AUDIO::BACKEND::leave();
  const Status status = ::enter(name);
  if (status != 0) {
    AUDIO::BACKEND::leave();
    if (::enter(kept) != 0)
      LOGGER::get(category + "choose").warn("No audio system opens a device");
  }
  AUDIO::BACKEND::carry(from);
  return status;
}

auto AUDIO::choose(const String &name) -> Status {
  const Flag silent = BACKEND::playback == BACKEND::SILENT;
  if (name == ::chosen && !silent) return 0;
  if (!BACKEND::changeable()) return name.empty() ? 0 : 1;
  if (!::offered(name)) {
    LOGGER::get(category + "choose")
      .warn("No audio system named %s here", name.c_str());
    return 1;
  }
  if (name.empty() || silent || !BACKEND::runs(name)) return ::cross(name);
  ::chosen = name;
  ::pin();
  return 0;
}
