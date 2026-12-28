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

#if SR_WINDOW_BACKEND == SR_GLFW
#include <test/keyboard/library.glfw.hpp>

namespace LIBRARY = KEYBOARD::LIBRARY;
using LIBRARY::state;

void KEYBOARD::press(INPUT::Chord chord) {
  for (const int act : {GLFW_PRESS, GLFW_RELEASE})
    state.button(
      LIBRARY::window(), GLFW_MOUSE_BUTTON_LEFT, act, LIBRARY::mask(chord));
}

void KEYBOARD::turn(INPUT::Chord chord) {
  LIBRARY::lean(chord, true);
  state.wheel(LIBRARY::window(), 0, 1);
  LIBRARY::lean(chord, false);
}

#endif
