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

#include <atomic>
#include <filesystem>
#include <island/audio/audio.internal.hpp>
#include "input.internal.hpp"

namespace {

constexpr STRING::Hot DUMMY = "dummy", DISK = "disk";
constexpr STRING::Hot READ = "SDL_AUDIO_DISK_INPUT_FILE";
constexpr STRING::Hot WRITTEN = "SDL_AUDIO_DISK_OUTPUT_FILE";
constexpr STRING::Hot MISSING = "/nonexistent/file";

std::atomic<Whole> pushes = 0;

void hear(const AUDIO::Sample *, Whole, void *) { ++pushes; }

auto hears() -> Flag {
  const Whole before = pushes.load();
  SDL_Delay(SETTLE);
  return pushes.load() > before;
}

}  // namespace

auto switched() -> Flag {
  const Whole stream = AUDIO::INPUT::create(RATE, STEREO, hear, nullptr);
  const auto scratch =
    std::filesystem::temp_directory_path() / "islands.input.system.raw";
  SDL_SetHint(READ, scratch.string().c_str());
  SDL_SetHint(WRITTEN, scratch.string().c_str());
  Flag ok = stream != AUDIO::INPUT::NONE && hears();
  ok = ok && AUDIO::choose(DISK) == 0 && hears();
  ok = ok && AUDIO::choose(DUMMY) == 0 && hears();
  SDL_SetHint(READ, MISSING);
  ok = ok && AUDIO::choose(DISK) == 0 && !hears();
  ok = ok && AUDIO::choose(DUMMY) == 0 && hears();
  AUDIO::INPUT::remove(stream);
  std::filesystem::remove(scratch);
  return ok && AUDIO::BACKEND::recorders() == 0;
}
