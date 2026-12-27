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
#include <test/keyboard/keyboard.internal.hpp>

namespace KEYBOARD::LIBRARY {

struct State {
  Vector<SDL_Event> events;
  SDL_Keymod mod = SDL_KMOD_NONE;
  Flag windows = false;
  SDL_Scancode place = SDL_SCANCODE_UNKNOWN;
  Whole bears = 0;
  Whole third = 0;
};

extern State state;

auto scan(Whole place) -> SDL_Scancode;

void send(const SDL_Event &event);
void key(SDL_Scancode code, SDL_Keycode name, Flag down, Flag repeat = false);
void write(Whole sign);

void lean(const INPUT::Chord &chord, Flag down);

}  // namespace KEYBOARD::LIBRARY
