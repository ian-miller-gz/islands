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

#include <common.hpp>

namespace AUDIO::BACKEND::ANSWERS {

class Library {
 public:
  explicit Library(STRING::Hot name) : object(SDL_LoadObject(name)) {}
  auto stands() const -> Flag { return object != nullptr; }
  template <typename Call>
  auto find(STRING::Hot name) const -> Call {
    return reinterpret_cast<Call>(SDL_LoadFunction(object, name));
  }

 private:
  SDL_SharedObject *object;
};

auto pipewire() -> Flag;
auto pulseaudio() -> Flag;
auto alsa() -> Flag;
auto jack() -> Flag;

}  // namespace AUDIO::BACKEND::ANSWERS
