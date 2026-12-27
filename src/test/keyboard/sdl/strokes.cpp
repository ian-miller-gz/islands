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

namespace LIBRARY = KEYBOARD::LIBRARY;
using LIBRARY::state;

void KEYBOARD::windows(Flag on) { state.windows = on; }

void KEYBOARD::begin() {}

void KEYBOARD::hold(const Stroke &stroke) {
  const Flag signing = state.windows && stroke.writes != stroke.bears;
  state.place = LIBRARY::scan(stroke.place);
  state.bears = stroke.bears;
  state.third = signing ? stroke.writes : 0;
  LIBRARY::lean(stroke.chord, true);
  LIBRARY::key(state.place, state.bears, true);
  LIBRARY::write(stroke.writes);
}

void KEYBOARD::lift(const Stroke &stroke) {
  LIBRARY::key(state.place, state.bears, false);
  LIBRARY::lean(stroke.chord, false);
}

void KEYBOARD::strike(const Stroke &stroke) {
  hold(stroke);
  lift(stroke);
}

void KEYBOARD::third(const Stroke &stroke) {
  state.mod = SDL_KMOD_RALT;
  strike(stroke);
  state.mod = SDL_KMOD_NONE;
}

void KEYBOARD::enter(INPUT::Chord chord, Flag pad) {
  const auto code = pad ? SDL_SCANCODE_KP_ENTER : SDL_SCANCODE_RETURN;
  const auto name = pad ? SDLK_KP_ENTER : SDLK_RETURN;
  LIBRARY::lean(chord, true);
  LIBRARY::key(code, name, true);
  LIBRARY::key(code, name, false);
  LIBRARY::lean(chord, false);
}

auto KEYBOARD::heard() -> Vector<INPUT::KEYS::Event> {
  WINDOW::BACKEND::poll();
  INPUT::process();
  return INPUT::KEYS::drain();
}

#endif
