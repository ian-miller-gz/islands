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
#include <common/platform/selection.hpp>
#include <island/window/backend.hpp>

#if SR_WINDOW_BACKEND == SR_GLFW
#include <test/keyboard/library.glfw.hpp>

namespace {

using namespace KEYBOARD;
using LIBRARY::state;

auto placed() -> Status {
  const Stroke stroke = {'Y', 'z', CONTROL};
  hold(stroke);
  const Flag chord = chorded('Z', CONTROL);
  const Flag held = INPUT::GET::held('Y') && !INPUT::GET::held('Z');
  lift(stroke);
  heard();
  return check(
    "a German Z is held at the place of Y",
    chord && held && !INPUT::GET::held('Y'));
}

auto told() -> Status {
  LIBRARY::lean(CONTROL, true);
  heard();
  const Flag down = INPUT::GET::chord().control;
  LIBRARY::lean(CONTROL, false);
  heard();
  return check(
    "a modifier key alone is told", down && !INPUT::GET::chord().control);
}

auto turned() -> Status {
  const auto one = [](const INPUT::Chord &chord) {
    LIBRARY::lean(chord, true);
    LIBRARY::key(GLFW_KEY_TAB, true, chord, chord);
    LIBRARY::key(GLFW_KEY_TAB, false, chord, chord);
    LIBRARY::lean(chord, false);
    return chorded(INPUT::KEYS::TAB, chord);
  };
  return check("Tab alone is Tab", one({})) |
         check("and under Shift it says so", one(SHIFT));
}

auto menu() -> Status {
  const auto one = [](const INPUT::Chord &chord) {
    LIBRARY::lean(chord, true);
    LIBRARY::key(GLFW_KEY_MENU, true, chord, chord);
    LIBRARY::key(GLFW_KEY_MENU, false, chord, chord);
    LIBRARY::lean(chord, false);
    return menued(chord);
  };
  return check("the Menu key is told once, at its press", one({})) |
         check("with what is held", one(SHIFT));
}

auto lost() -> Status {
  LIBRARY::lean(ALT, true);
  state.focus(LIBRARY::window(), GLFW_FALSE);
  state.down.clear();
  heard();
  return check(
    "a window that loses the keyboard holds none", !INPUT::GET::chord().alt);
}

}  // namespace

auto KEYBOARD::apart() -> Status {
  Status status = ::placed() | ::told() | ::turned() | ::menu() | ::lost();
#if SR_PLATFORM == SR_POSIX
  status |= LIBRARY::composed();
#elif SR_PLATFORM == SR_WINDOWS
  status |= LIBRARY::dead();
#endif
  return status;
}

#endif
