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
#include <island/audio/audio.answers.hpp>
#include <island/audio/audio.internal.hpp>
#include <common.hpp>

auto AUDIO::BACKEND::ANSWERS::alsa() -> Flag {
  const Library library("libasound.so.2");
  if (!library.stands()) return false;
  const auto next = library.find<int (*)(int *)>("snd_card_next");
  int card = -1;
  return next != nullptr && next(&card) == 0 && card >= 0;
}

auto AUDIO::BACKEND::ANSWERS::jack() -> Flag {
  constexpr int UNSTARTED = 1;
  const Library library("libjack.so.0");
  if (!library.stands()) return false;
  using Open = void *(*)(const Char *, int, int *, ...);
  using Hush = void (*)(void (*)(const Char *));
  const auto open = library.find<Open>("jack_client_open");
  const auto end = library.find<int (*)(void *)>("jack_client_close");
  if (open == nullptr || end == nullptr) return false;
  for (STRING::Hot told : {"jack_set_error_function", "jack_set_info_function"})
    if (const auto hush = library.find<Hush>(told)) hush([](const Char *) {});
  int status = 0;
  void *client = open("islands", UNSTARTED, &status);
  if (client != nullptr) end(client);
  return client != nullptr;
}

namespace {
namespace ANSWERS = AUDIO::BACKEND::ANSWERS;

struct Way {
  STRING::Hot name;
  auto (*answers)() -> Flag;
};

constexpr Way WAYS[] = {
  {"pipewire", ANSWERS::pipewire},
  {"pulseaudio", ANSWERS::pulseaudio},
  {"alsa", ANSWERS::alsa},
  {"jack", ANSWERS::jack}};

}  // namespace

auto AUDIO::BACKEND::answers(const String &system) -> Flag {
  const auto way = std::ranges::find(::WAYS, system, &::Way::name);
  return way != std::end(::WAYS) && way->answers();
}
