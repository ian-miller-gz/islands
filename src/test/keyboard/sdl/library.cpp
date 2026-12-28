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
#include <island/window/backend.hpp>

#if SR_WINDOW_BACKEND == SR_SDL3
#include <common/unicode.hpp>
#include <test/keyboard/library.sdl.hpp>
#include <utility>

namespace LIBRARY = KEYBOARD::LIBRARY;
using LIBRARY::state;

LIBRARY::State KEYBOARD::LIBRARY::state;

extern "C" {

bool SDL_PollEvent(SDL_Event *event) {
  if (state.events.empty()) return false;
  *event = state.events.front();
  state.events.erase(state.events.begin());
  return true;
}

SDL_Keymod SDL_GetModState() { return state.mod; }
const char *SDL_GetPlatform() { return state.windows ? "Windows" : "Linux"; }
bool SDL_GetWindowRelativeMouseMode(SDL_Window *) { return false; }

SDL_Keycode SDL_GetKeyFromScancode(SDL_Scancode code, SDL_Keymod mod, bool) {
  if (code == state.place && state.third != 0 && (mod & SDL_KMOD_MODE) != 0)
    return state.third;
  if (code == state.place) return state.bears;
  if (code >= SDL_SCANCODE_A && code <= SDL_SCANCODE_Z)
    return 'a' + static_cast<SDL_Keycode>(code - SDL_SCANCODE_A);
  if (code >= SDL_SCANCODE_1 && code <= SDL_SCANCODE_9)
    return '1' + static_cast<SDL_Keycode>(code - SDL_SCANCODE_1);
  return code == SDL_SCANCODE_COMMA ? ',' : SDLK_UNKNOWN;
}
}

auto LIBRARY::scan(Whole place) -> SDL_Scancode {
  if (place >= 'A' && place <= 'Z')
    return static_cast<SDL_Scancode>(SDL_SCANCODE_A + place - 'A');
  return place == ';' ? SDL_SCANCODE_SEMICOLON : SDL_SCANCODE_UNKNOWN;
}

void LIBRARY::send(const SDL_Event &event) {
  state.events.push_back(event);
  WINDOW::BACKEND::poll();
}

void LIBRARY::key(SDL_Scancode code, SDL_Keycode name, Flag down, Flag repeat) {
  SDL_Event event = {};
  event.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
  event.key.scancode = code;
  event.key.key = name;
  event.key.mod = state.mod;
  event.key.down = down;
  event.key.repeat = repeat;
  send(event);
}

void LIBRARY::write(Whole sign) {
  if (sign == 0) return;
  const String text = UNICODE::encode(sign);
  SDL_Event event = {};
  event.type = SDL_EVENT_TEXT_INPUT;
  event.text.text = text.c_str();
  send(event);
}

#endif
