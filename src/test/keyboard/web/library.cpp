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

#if SR_WINDOW_BACKEND == SR_WEB
#include <cstdio>
#include <test/keyboard/library.web.hpp>

using KEYBOARD::LIBRARY::state;

KEYBOARD::LIBRARY::State KEYBOARD::LIBRARY::state;

extern "C" {

EMSCRIPTEN_RESULT emscripten_set_keydown_callback_on_thread(
  const char *, void *, bool, em_key_callback_func given, pthread_t) {
  state.down = given;
  return EMSCRIPTEN_RESULT_SUCCESS;
}

EMSCRIPTEN_RESULT emscripten_set_keyup_callback_on_thread(
  const char *, void *, bool, em_key_callback_func given, pthread_t) {
  state.up = given;
  return EMSCRIPTEN_RESULT_SUCCESS;
}

EMSCRIPTEN_RESULT emscripten_set_mousemove_callback_on_thread(
  const char *, void *, bool, em_mouse_callback_func, pthread_t) {
  return EMSCRIPTEN_RESULT_SUCCESS;
}

EMSCRIPTEN_RESULT emscripten_set_mousedown_callback_on_thread(
  const char *, void *, bool, em_mouse_callback_func given, pthread_t) {
  state.press = given;
  return EMSCRIPTEN_RESULT_SUCCESS;
}

EMSCRIPTEN_RESULT emscripten_set_mouseup_callback_on_thread(
  const char *, void *, bool, em_mouse_callback_func given, pthread_t) {
  state.release = given;
  return EMSCRIPTEN_RESULT_SUCCESS;
}

EMSCRIPTEN_RESULT emscripten_set_wheel_callback_on_thread(
  const char *, void *, bool, em_wheel_callback_func given, pthread_t) {
  state.wheel = given;
  return EMSCRIPTEN_RESULT_SUCCESS;
}
}

void KEYBOARD::LIBRARY::key(
  const String &code, const String &key, const INPUT::Chord &chord, Flag down) {
  EmscriptenKeyboardEvent event = {};
  std::snprintf(event.code, sizeof event.code, "%s", code.c_str());
  std::snprintf(event.key, sizeof event.key, "%s", key.c_str());
  event.ctrlKey = chord.control;
  event.shiftKey = chord.shift;
  event.altKey = chord.alt;
  constexpr unsigned RETURN = 13, MENU = 93;
  if (key == "Enter") event.keyCode = RETURN;
  if (key == "ContextMenu") event.keyCode = MENU;
  if (code == "NumpadEnter") event.location = DOM_KEY_LOCATION_NUMPAD;
  (down ? state.down : state.up)(0, &event, nullptr);
}

#endif
