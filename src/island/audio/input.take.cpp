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
#include <algorithm>
#include <island/audio/audio.hpp>
#include <island/audio/audio.internal.hpp>
#include <island/audio/input.internal.hpp>
#include <common.hpp>
#include <logger.hpp>
static const String category = "~/island/audio::";

auto AUDIO::INPUT::bound(Stream &stream, Whole rate, BACKEND::Device onto)
  -> Flag {
  const Whole there = BACKEND::lanes(onto), from = BACKEND::from(stream.device);
  auto &logger = LOGGER::get(category + "create");
  if (
    stream.first < from ||
    (stream.first > from && stream.first >= from + there)) {
    logger.error(
      "Stream refused: the device stands open from input %zu, asked %zu",
      from + 1, stream.first + 1);
    return false;
  }
  stream.skip = stream.first - from;
  const Flag picks = there > stream.channels || stream.skip != 0;
  stream.lanes = picks ? there : stream.channels;
  stream.scratch.resize(BACKEND::CHUNK * stream.lanes);
  stream.sdl = BACKEND::bind(rate, stream.lanes, onto);
  if (stream.sdl == nullptr) logger.error("Stream refused: %s", SDL_GetError());
  return stream.sdl != nullptr;
}

auto AUDIO::INPUT::take(Stream &stream, Sample *into, Whole frames) -> Whole {
  const Whole stride = sizeof(Sample) * stream.lanes;
  const Whole most = std::min(frames, BACKEND::CHUNK);
  Sample *held = stream.scratch.data();
  const int took =
    SDL_GetAudioStreamData(stream.sdl, held, static_cast<int>(most * stride));
  if (took <= 0) return 0;
  const Whole came = static_cast<Whole>(took) / stride;
  for (Whole frame = 0; frame < came; ++frame)
    for (Whole channel = 0; channel < stream.channels; ++channel)
      into[frame * stream.channels + channel] = held
        [frame * stream.lanes +
         std::min(stream.skip + channel, stream.lanes - 1)];
  return came;
}
