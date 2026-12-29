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
#include <test/keyboard/library.sdl.hpp>

namespace {

using namespace KEYBOARD;
using LIBRARY::state;

auto repeated(const Stroke &stroke, Whole letter) {
  hold(stroke);
  for (int count = 0; count < 2; count += 1) {
    LIBRARY::key(state.place, state.bears, true, true);
    LIBRARY::write(letter);
  }
  lift(stroke);
  return heard();
}

auto thrice(
  const Vector<INPUT::KEYS::Event> &events, Whole code, INPUT::Chord chord)
  -> Flag {
  Flag right = events.size() == 3;
  for (const auto &event : events)
    right = right && event.codepoint == code &&
            same({event.control, event.shift, event.alt}, chord);
  return right;
}

auto chords() -> Status {
  const auto both = repeated({'Z', 'z', BOTH}, 'z');
  const auto one = repeated({'Z', 'z', CONTROL}, 'z');
  return check(
           "a held Ctrl+Alt+Z repeats as the chord", thrice(both, 'Z', BOTH)) |
         check("and a held Ctrl+Z", thrice(one, 'Z', CONTROL));
}

auto letters() -> Status {
  const auto plain = repeated({'Z', 'z', {}, 'z'}, 'z');
  windows(true);
  const auto sign = repeated({'Q', 'q', BOTH, '@'}, '@');
  windows(false);
  return check("a held letter repeats as text", thrice(plain, 'z', {})) |
         check("and so does a sign on Windows", thrice(sign, '@', {}));
}

auto dead() -> Status {
  windows(true);
  hold({'E', 'e', BOTH});
  state.third = SDLK_GRAVE;
  heard();
  LIBRARY::key(state.place, state.bears, true, true);
  const Flag none = heard().empty();
  lift({'E', 'e', BOTH});
  windows(false);
  return check("a dead sign strikes no chord", none);
}

auto asked() -> Status {
  state.mod = SDL_KMOD_LCTRL;
  heard();
  const Flag down = INPUT::GET::chord().control;
  state.mod = SDL_KMOD_NONE;
  heard();
  return check(
    "the platform is asked after a poll", down && !INPUT::GET::chord().control);
}

auto menu() -> Status {
  LIBRARY::key(SDL_SCANCODE_APPLICATION, SDLK_APPLICATION, true);
  LIBRARY::key(SDL_SCANCODE_APPLICATION, SDLK_APPLICATION, false);
  return check("the Menu key is told once, at its press", menued({}));
}

}  // namespace

auto KEYBOARD::apart() -> Status {
  return ::chords() | ::letters() | ::dead() | ::asked() | ::menu();
}

#endif
