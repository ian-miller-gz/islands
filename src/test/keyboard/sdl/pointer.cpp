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
#include <island/window/backend.hpp>

#if SR_WINDOW_BACKEND == SR_SDL3
#include <test/keyboard/library.sdl.hpp>

namespace {

namespace LIBRARY = KEYBOARD::LIBRARY;
using LIBRARY::state;

struct Leaning {
  SDL_Scancode code;
  SDL_Keycode name;
  SDL_Keymod mod;
  Flag INPUT::Chord::*holds;
};

constexpr Leaning LEANING[] = {
  {SDL_SCANCODE_LCTRL, SDLK_LCTRL, SDL_KMOD_LCTRL, &INPUT::Chord::control},
  {SDL_SCANCODE_LSHIFT, SDLK_LSHIFT, SDL_KMOD_LSHIFT, &INPUT::Chord::shift},
  {SDL_SCANCODE_LALT, SDLK_LALT, SDL_KMOD_LALT, &INPUT::Chord::alt}};

}  // namespace

void LIBRARY::lean(const INPUT::Chord &chord, Flag down) {
  for (const auto &one : ::LEANING) {
    if (!(chord.*one.holds)) continue;
    state.mod = static_cast<SDL_Keymod>(state.mod ^ one.mod);
    key(one.code, one.name, down);
  }
}

void KEYBOARD::press(INPUT::Chord chord) {
  LIBRARY::lean(chord, true);
  for (const auto kind :
       {SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_EVENT_MOUSE_BUTTON_UP}) {
    SDL_Event event = {};
    event.type = kind;
    event.button.button = SDL_BUTTON_LEFT;
    LIBRARY::send(event);
  }
  LIBRARY::lean(chord, false);
}

void KEYBOARD::turn(INPUT::Chord chord) {
  SDL_Event event = {};
  event.type = SDL_EVENT_MOUSE_WHEEL;
  event.wheel.y = 1;
  LIBRARY::lean(chord, true);
  LIBRARY::send(event);
  LIBRARY::lean(chord, false);
}

#endif
