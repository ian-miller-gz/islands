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

#include <algorithm>
#include <atomic>
#include <filesystem>
#include <island/audio/output.internal.hpp>
#include "output.internal.hpp"

namespace {

constexpr STRING::Hot DISK = "disk", ELSEWHERE = "pipewire";
constexpr STRING::Hot WRITTEN = "SDL_AUDIO_DISK_OUTPUT_FILE";
constexpr STRING::Hot BARRED = "/nonexistent/file";
constexpr Uint32 PAUSE = 200;

std::atomic<Whole> pulls = 0;

auto silence(AUDIO::Sample *into, Whole frames, void *) -> Whole {
  std::fill_n(into, frames * STEREO, AUDIO::Sample(0));
  ++pulls;
  return frames;
}

auto scratch() -> std::filesystem::path {
  return std::filesystem::temp_directory_path() / "islands.output.system.raw";
}

auto runs(STRING::Hot name) -> Flag {
  return AUDIO::GET::report().driver == name;
}

auto plays(Whole fed) -> Flag {
  const Whole before = pulls.load();
  AUDIO::OUTPUT::feed(fed, Vector<AUDIO::Sample>(SECOND * STEREO));
  const Whole queued = AUDIO::GET::queued(fed);
  SDL_Delay(PAUSE);
  return pulls.load() > before && AUDIO::GET::queued(fed) < queued;
}

auto listed() -> Flag {
  const auto systems = AUDIO::GET::systems();
  return systems.size() == 2 && systems[0].name == DUMMY &&
         systems[1].name == DISK;
}

}  // namespace

auto switched() -> Flag {
  const auto roster = AUDIO::OUTPUT::GET::devices();
  const String device = roster.empty() ? String() : roster[0].name;
  const Whole fed = AUDIO::OUTPUT::create(RATE, STEREO);
  const Whole pull =
    AUDIO::OUTPUT::create(RATE, STEREO, device, silence, nullptr);
  const Whole clip =
    AUDIO::play(Vector<AUDIO::Sample>(SECOND), RATE, MONO, true);
  Flag ok = listed() && runs(DUMMY) && plays(fed);
  ok = ok && AUDIO::choose(ELSEWHERE) == 1 && runs(DUMMY) && plays(fed);
  SDL_SetHint(WRITTEN, scratch().string().c_str());
  ok = ok && AUDIO::choose(DISK) == 0 && runs(DISK) && plays(fed);
  ok = ok && AUDIO::choose(DUMMY) == 0 && runs(DUMMY) && plays(fed);
  SDL_SetHint(WRITTEN, BARRED);
  ok = ok && AUDIO::choose(DISK) == 1 && runs(DUMMY) && plays(fed);
  ok = ok && AUDIO::choose(AUDIO::AUTOMATIC) == 0 && runs(DUMMY) && plays(fed);
  ok = ok && AUDIO::BACKEND::live() > 0;
  AUDIO::stop(clip);
  AUDIO::OUTPUT::remove(pull);
  AUDIO::OUTPUT::remove(fed);
  std::filesystem::remove(scratch());
  return ok;
}

auto awaited() -> Flag {
  using AUDIO::OUTPUT::at;
  const Whole fed = AUDIO::OUTPUT::create(RATE, STEREO);
  const Whole pull = AUDIO::OUTPUT::create(RATE, STEREO, silence, nullptr);
  const auto rests = [&] {
    const Whole before = pulls.load();
    AUDIO::OUTPUT::feed(fed, Vector<AUDIO::Sample>(SECOND * STEREO));
    SDL_Delay(PAUSE);
    return pulls.load() == before && AUDIO::GET::queued(fed) == 0;
  };
  SDL_SetHint(WRITTEN, scratch().string().c_str());
  Flag ok = plays(fed);
  at(fed)->name = at(pull)->name = "Interface";
  ok = ok && AUDIO::choose(DISK) == 0 && runs(DISK) && rests();
  AUDIO::buffer(512);
  ok = ok && rests();
  at(fed)->name = at(pull)->name = "";
  ok = ok && AUDIO::choose(DUMMY) == 0 && runs(DUMMY) && plays(fed);
  AUDIO::buffer(AUDIO::UNSTATED);
  AUDIO::OUTPUT::remove(pull);
  AUDIO::OUTPUT::remove(fed);
  std::filesystem::remove(scratch());
  return ok;
}

auto retried() -> Flag {
  const Whole fed = AUDIO::OUTPUT::create(RATE, STEREO);
  const Whole pull = AUDIO::OUTPUT::create(RATE, STEREO, silence, nullptr);
  SDL_SetHint(WRITTEN, scratch().string().c_str());
  Flag ok = AUDIO::choose(DISK) == 0 && plays(fed);
  AUDIO::replugged();
  SDL_SetHint(WRITTEN, BARRED);
  ok = ok && AUDIO::buffer(512) == 1 && !runs(DISK) && !AUDIO::replugged();
  SDL_SetHint(WRITTEN, scratch().string().c_str());
  for (Whole asked = 0; asked < SECOND / PAUSE && !runs(DISK); ++asked) {
    SDL_Delay(PAUSE);
    AUDIO::replugged();
  }
  ok = ok && runs(DISK) && plays(fed);
  ok = AUDIO::choose(DUMMY) == 0 && ok;
  AUDIO::buffer(AUDIO::UNSTATED);
  AUDIO::OUTPUT::remove(pull);
  AUDIO::OUTPUT::remove(fed);
  std::filesystem::remove(scratch());
  return ok;
}
