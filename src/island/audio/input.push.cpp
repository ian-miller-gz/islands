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
#include <island/audio/audio.hpp>
#include <island/audio/audio.internal.hpp>
#include <island/audio/input.internal.hpp>
#include <common.hpp>
#include <logger.hpp>
static const String category = "~/island/audio::";

static void SDLCALL source(void *seat, SDL_AudioStream *, int, int) {
  AUDIO::BACKEND::leash();
  auto *live = static_cast<AUDIO::INPUT::Stream *>(seat);
  for (;;) {
    const Whole took =
      AUDIO::INPUT::take(*live, live->scratch.data(), AUDIO::BACKEND::CHUNK);
    if (took == 0) break;
    live->push(live->scratch.data(), took, live->listener);
    if (took < AUDIO::BACKEND::CHUNK) break;
  }
}

auto AUDIO::INPUT::create(Whole rate, Whole channels, Push push, void *listener)
  -> Handle {
  return create(rate, channels, "", push, listener);
}

auto AUDIO::INPUT::create(
  Whole rate, Whole channels, const String &device, Push push, void *listener)
  -> Handle {
  return create(rate, channels, device, 0, push, listener);
}

auto AUDIO::INPUT::create(
  Whole rate, Whole channels, const String &device, Whole first, Push push,
  void *listener) -> Handle {
  if (!push || refused(rate, channels)) return NONE;
  Stream made{nullptr, channels, push, listener};
  made.device = BACKEND::banked(device, first), made.first = first % LANES;
  const auto onto = opened(made.device);
  if (onto == BACKEND::SILENT) return NONE;
  if (!bound(made, rate, onto)) return released(made.device), NONE;
  const Handle stream = seat(std::move(made));
  SDL_SetAudioStreamPutCallback(at(stream)->sdl, source, at(stream));
  return stream;
}
