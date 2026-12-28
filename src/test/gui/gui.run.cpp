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
#include <island/gui/backend/native/native.hpp>
#include <iostream>
#include <test/gui/gui.run.hpp>

namespace {

namespace NATIVE = GUI::BACKEND::NATIVE;

constexpr Float LINE = 12.0f, ADVANCE = 8.0f;
constexpr Float PAD = 4.0f;
constexpr Whole BAND = 5;

GUI::Handle bench = GUI::NONE;
STRING::Hot mode = "", node = "";
GUI::Position corner;

auto found() -> Whole {
  Whole index = GUI::PARENTLESS;
  GUI::find(::bench, ::node, index);
  return index;
}

auto column(Whole mark) -> Float {
  const auto &chrome = NATIVE::mirror(::bench);
  const auto *box = GFX::BUFFERS::GET::data<GUI::Element>(chrome.buffer) +
                    chrome.slots[::found()].first;
  return (box[mark].x - ::corner.x) / ::ADVANCE;
}

auto stood() -> String {
  const auto &rows = NATIVE::mirror(::bench).lines[::found()].rows;
  return rows.empty() ? String("-") : rows.front();
}

}  // namespace

auto RUN::open(STRING::Hot name, STRING::Hot layout, STRING::Hot id) -> Status {
  const String text = layout;
  rescale(1.0f);
  metrics(::LINE, ::ADVANCE);
  ::mode = name;
  ::node = id;
  ::bench = GUI::load(name, Vector<Byte>(text.begin(), text.end()));
  Status status = check("load", ::bench != GUI::NONE);
  status |= check("place", GUI::place(::bench, WHOLE) == 0);
  status |= check("focus", GUI::focus(::bench, true) == 0);
  return status | check("seat", GUI::edit(::bench, id) == 0);
}

auto RUN::sheet() -> GUI::Handle { return ::bench; }

void RUN::turn(STRING::Hot id, Float x, Float y) {
  ::node = id;
  ::corner = {x + ::PAD, y};
}

auto RUN::spot(Float letters) -> GUI::Position {
  return {::corner.x + letters * ::ADVANCE, ::corner.y};
}

void RUN::write(STRING::Hot text) {
  GUI::set(::bench, ::node, GUI::Text{text});
}

void RUN::look(STRING::Hot name) {
  GUI::poll();
  GFX::Pass pass = {.viewport = WHOLE};
  GUI::flush(::bench, pass);
  const auto caret = GUI::GET::caret(::bench, ::node);
  std::cout << ::mode << " " << name << ": shows=" << ::stood()
            << " caret=" << caret.at << "," << caret.from
            << " drawn=" << ::column(::BAND + 1) << "," << ::column(::BAND)
            << std::endl;
}
