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
#include <island/gui/backend/selection.hpp>
#include <test/gui/gui.internal.hpp>

#if SR_GUI_BACKEND == SR_NATIVE

#include <island/graphics/backend/resources.hpp>
#include <island/gui/backend/native/native.hpp>

namespace {

GUI::Handle bench = GUI::NONE;

void fold() {
  GUI::poll();
  GFX::Pass pass = {.viewport = WHOLE};
  GUI::flush(::bench, pass);
}

}  // namespace

auto RING::adopt(GUI::Handle document) -> Flag {
  ::bench = document;
  GUI::place(document, WHOLE);
  GUI::focus(document, true);
  ::fold();
  return document != GUI::NONE;
}

auto RING::load(STRING::Hot name, STRING::Hot layout) -> Status {
  const String text = layout;
  rescale(1.0f);
  return check(
    name, adopt(GUI::load(name, Vector<Byte>(text.begin(), text.end()))));
}

auto RING::sheet() -> GUI::Handle { return ::bench; }

void RING::press(const INPUT::KEYS::Event &event) {
  typed({event});
  ::fold();
}

void RING::click(GUI::Position at) {
  flick(at.x, at.y);
  ::fold();
  aim(at.x, at.y);
  ::fold();
}

auto RING::at(const String &id) -> Flag {
  return GUI::GET::editing(::bench) == id;
}

auto RING::tab(const String &id, Flag back) -> Flag {
  press({INPUT::KEYS::TEXT, INPUT::KEYS::TAB, false, back});
  return at(id) && GUI::GET::keyed(::bench).codepoint == 0;
}

auto RING::ended(Flag back) -> Flag {
  press({INPUT::KEYS::TEXT, INPUT::KEYS::TAB, false, back});
  const auto left = GUI::GET::keyed(::bench);
  return at("") && left.codepoint == INPUT::KEYS::TAB && left.shift == back;
}

auto RING::rimmed(STRING::Hot id) -> Flag {
  Whole node = GUI::PARENTLESS;
  if (GUI::find(::bench, id, node) != 0) return false;
  const auto &chrome = GUI::BACKEND::NATIVE::mirror(::bench);
  const auto &north = GFX::BUFFERS::GET::data<GUI::Element>(
    chrome.buffer)[chrome.slots[node].first + 1];
  return north.y < GUI::GET::origin(::bench, id).y && north.h > 0.0f;
}

#endif
