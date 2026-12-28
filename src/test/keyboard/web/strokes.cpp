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
#include <common/unicode.hpp>
#include <island/window/backend/web/window.internal.hpp>
#include <test/keyboard/library.web.hpp>

namespace {

namespace LIBRARY = KEYBOARD::LIBRARY;
using LIBRARY::state;

auto coded(Whole place) -> String {
  return place == ';' ? String("Semicolon")
                      : String("Key") + static_cast<Char>(place);
}

auto named(const KEYBOARD::Stroke &stroke) -> String {
  return UNICODE::encode(stroke.writes != 0 ? stroke.writes : stroke.bears);
}

auto pointed(const INPUT::Chord &chord) -> EmscriptenMouseEvent {
  EmscriptenMouseEvent event = {};
  event.ctrlKey = chord.control;
  event.shiftKey = chord.shift;
  event.altKey = chord.alt;
  return event;
}

}  // namespace

void KEYBOARD::windows(Flag on) { state.signing = on; }

void KEYBOARD::begin() {
  WINDOW::BACKEND::WEB::wire();
  WINDOW::BACKEND::WEB::track();
}

void KEYBOARD::hold(const Stroke &stroke) {
  LIBRARY::key(::coded(stroke.place), ::named(stroke), stroke.chord, true);
}

void KEYBOARD::lift(const Stroke &stroke) {
  LIBRARY::key(::coded(stroke.place), ::named(stroke), stroke.chord, false);
}

void KEYBOARD::strike(const Stroke &stroke) {
  hold(stroke);
  lift(stroke);
}

void KEYBOARD::third(const Stroke &stroke) {
  const INPUT::Chord told = state.signing ? BOTH : INPUT::Chord{};
  LIBRARY::key("AltRight", "AltGraph", told, true);
  strike({stroke.place, stroke.bears, told, stroke.writes});
  LIBRARY::key("AltRight", "AltGraph", {}, false);
}

void KEYBOARD::enter(INPUT::Chord chord, Flag pad) {
  LIBRARY::key(pad ? "NumpadEnter" : "Enter", "Enter", chord, true);
}

void KEYBOARD::press(INPUT::Chord chord) {
  const auto event = ::pointed(chord);
  state.press(EMSCRIPTEN_EVENT_MOUSEDOWN, &event, nullptr);
  state.release(EMSCRIPTEN_EVENT_MOUSEUP, &event, nullptr);
}

void KEYBOARD::turn(INPUT::Chord chord) {
  EmscriptenWheelEvent event = {};
  event.mouse = ::pointed(chord);
  event.deltaY = 1;
  state.wheel(EMSCRIPTEN_EVENT_WHEEL, &event, nullptr);
}

auto KEYBOARD::heard() -> Vector<INPUT::KEYS::Event> {
  INPUT::process();
  return INPUT::KEYS::drain();
}

#endif
