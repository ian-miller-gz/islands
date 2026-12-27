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

#if SR_WINDOW_BACKEND == SR_GLFW
#include <island/window/backend/glfw/window.internal.hpp>
#include <test/keyboard/library.glfw.hpp>

namespace {

namespace LIBRARY = KEYBOARD::LIBRARY;
using LIBRARY::state;

void type(Whole sign) {
  if (sign != 0) state.character(LIBRARY::window(), sign);
}

}  // namespace

void KEYBOARD::windows(Flag on) {
  state.platform = on ? GLFW_PLATFORM_WIN32 : GLFW_PLATFORM_X11;
}

void KEYBOARD::begin() {
  WINDOW::BACKEND::GLFW::window = LIBRARY::window();
  WINDOW::BACKEND::GLFW::wire(LIBRARY::window());
  WINDOW::BACKEND::GLFW::track(LIBRARY::window());
}

void KEYBOARD::hold(const Stroke &stroke) {
  state.place = stroke.place;
  state.bears = stroke.bears;
  LIBRARY::lean(stroke.chord, true);
  LIBRARY::key(
    static_cast<int>(stroke.place), true, stroke.chord, stroke.chord);
  ::type(stroke.writes);
}

void KEYBOARD::lift(const Stroke &stroke) {
  LIBRARY::key(
    static_cast<int>(stroke.place), false, stroke.chord, stroke.chord);
  LIBRARY::lean(stroke.chord, false);
}

void KEYBOARD::strike(const Stroke &stroke) {
  hold(stroke);
  lift(stroke);
}

void KEYBOARD::third(const Stroke &stroke) {
  const int place = static_cast<int>(stroke.place);
  LIBRARY::key(GLFW_KEY_RIGHT_ALT, true, {}, BOTH);
  LIBRARY::key(place, true, BOTH, BOTH);
  ::type(stroke.writes);
  LIBRARY::key(place, false, BOTH, BOTH);
  LIBRARY::key(GLFW_KEY_RIGHT_ALT, false, BOTH, {});
}

void KEYBOARD::enter(INPUT::Chord chord, Flag pad) {
  const int code = pad ? GLFW_KEY_KP_ENTER : GLFW_KEY_ENTER;
  LIBRARY::lean(chord, true);
  LIBRARY::key(code, true, chord, chord);
  LIBRARY::key(code, false, chord, chord);
  LIBRARY::lean(chord, false);
}

auto KEYBOARD::heard() -> Vector<INPUT::KEYS::Event> {
  WINDOW::BACKEND::poll();
  INPUT::process();
  return INPUT::KEYS::drain();
}

#endif
