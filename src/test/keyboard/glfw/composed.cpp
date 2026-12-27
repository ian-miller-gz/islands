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
#include <test/keyboard/library.glfw.hpp>

namespace {

using namespace KEYBOARD;
using LIBRARY::state;

constexpr INPUT::Chord SHIFT = {false, true, false};
constexpr uint32_t SHIFTED = 1, CONTROLLED = 4, ALTERED = 8;
constexpr Whole FURTHER = 1;

void moved() {
  state.motion(LIBRARY::window(), 0, 0);
  heard();
}

auto kept(STRING::Hot name) -> Status {
  LIBRARY::lean(SHIFT, true);
  moved();
  const Flag down = INPUT::GET::chord().shift;
  LIBRARY::lean(SHIFT, false);
  moved();
  return check(name, down && !INPUT::GET::chord().shift);
}

auto silent() -> Status {
  LIBRARY::compose(false, false);
  Status status = ::kept("without the client library the callbacks serve");
  LIBRARY::compose(true, false);
  status |= ::kept("without a keyboard on the seat too");
  LIBRARY::compose(false, false);
  return status;
}

auto asked() -> Status {
  LIBRARY::compose(true, true, CONTROLLED);
  moved();
  const Flag down = INPUT::GET::chord().control;
  state.wheel(LIBRARY::window(), 0, 1);
  heard();
  const Flag notch = INPUT::GET::pointer().control;
  LIBRARY::compose(true, true);
  moved();
  return check(
           "the platform is asked after a poll",
           down && !INPUT::GET::chord().control) |
         check("and a notch has what it said", notch);
}

auto shut() -> Status {
  WINDOW::BACKEND::EXTRAS::open(FURTHER, "further", 1, 1);
  state.focus(LIBRARY::window(), GLFW_FALSE);
  state.focus(LIBRARY::further(), GLFW_TRUE);
  LIBRARY::compose(true, true, ALTERED);
  moved();
  const Flag down = INPUT::GET::chord().alt;
  WINDOW::BACKEND::EXTRAS::shut(FURTHER);
  LIBRARY::compose(true, true, SHIFTED);
  moved();
  return check(
    "a window destroyed with the keyboard leaves none asked",
    down && same(INPUT::GET::chord(), {}));
}

}  // namespace

auto KEYBOARD::LIBRARY::composed() -> Status {
  state.platform = GLFW_PLATFORM_WAYLAND;
  state.focus(window(), GLFW_TRUE);
  Status status = ::silent();
  status |= ::asked();
  status |= ::shut();
  state.platform = GLFW_PLATFORM_X11;
  return status;
}

#endif
