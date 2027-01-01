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
#pragma once

#include <SDL3/SDL.h>

#include <island/audio/audio.hpp>
#include <island/audio/audio.internal.hpp>

namespace AUDIO::INPUT {

struct Stream {
  SDL_AudioStream *sdl;
  Whole channels;
  Push push = nullptr;
  void *listener = nullptr;
  Vector<Sample> scratch;
  String device;
  Whole first = 0;
  Whole lanes = 0;
  Whole skip = 0;
};

auto refused(Whole rate, Whole channels) -> Flag;
auto opened(const String &device, Whole first) -> BACKEND::Device;
void released(const String &device);

auto seat(Stream stream) -> Handle;
auto at(Handle stream) -> Stream *;

auto bound(Stream &stream, Whole rate, BACKEND::Device onto) -> Flag;

auto take(Stream &stream, Sample *into, Whole frames) -> Whole;

}  // namespace AUDIO::INPUT
