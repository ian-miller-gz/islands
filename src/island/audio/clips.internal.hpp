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
#pragma once

#include <SDL3/SDL.h>

#include <island/audio/audio.hpp>
#include <island/audio/audio.internal.hpp>

namespace AUDIO::BACKEND {
struct Clip {
  SDL_AudioStream *sdl;
  Device device = SILENT;
  Vector<Uint8> loop;
};

struct Queued {
  Handle id;
  SDL_AudioSpec spec;
  Vector<Uint8> bytes;
  Flag loop;
  Float gain;
};

extern Map<Handle, Clip> clips;
extern Vector<Queued> waiting;

void reap();

auto arm(
  Handle id, const SDL_AudioSpec &spec, const void *data, int bytes, Flag loop,
  Float gain) -> Flag;
}  // namespace AUDIO::BACKEND
