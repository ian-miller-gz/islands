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
#include <island/gui/backend/selection.hpp>
#include <test/gui/gui.internal.hpp>

#if SR_GUI_BACKEND == SR_NATIVE

namespace {

constexpr STRING::Hot LAYOUT =
  "panel deck w=400 h=300 border=1\n"
  "  button near x=300 y=10 w=60 h=20\n"
  "  panel bar x=10 y=10 w=200 h=100 visible=false\n"
  "    button door x=5 y=5 w=60 h=20\n"
  "      label name x=1 y=1 w=20 h=10\n";

auto flushed(GUI::Handle page) -> Whole {
  const Whole mark = GUI::GET::writes();
  GFX::Pass pass = {.viewport = WHOLE};
  GUI::flush(page, pass);
  return GUI::GET::writes() - mark;
}

auto stands(GUI::Handle page, STRING::Hot id, GUI::Position at, Float wide)
  -> Flag {
  return GUI::GET::origin(page, id) == at &&
         GUI::GET::measured(page, id).w == wide;
}

Status still(GUI::Handle page) {
  GUI::set(page, "door", GUI::Position{25.0f, 15.0f});
  GUI::set(page, "door", GUI::Extent{80.0f, 20.0f});
  Status status = check("unseen a place lays nothing", ::flushed(page) == 0);
  GUI::set(page, "door", GUI::Depth{2.0f});
  status |= check("unseen a depth lays nothing", ::flushed(page) == 0);
  GUI::set(page, "door", GUI::Clipping{true});
  status |= check("unseen a clip lays nothing", ::flushed(page) == 0);
  GUI::set(page, "door", GUI::Visibility{false});
  status |= check("unseen a visibility lays nothing", ::flushed(page) == 0);
  GUI::set(page, "door", GUI::Visibility{true});
  ::flushed(page);
  GUI::set(page, "name", GUI::Depth{1.0f});
  GUI::set(page, "name", GUI::Extent{30.0f, 10.0f});
  status |= check("unseen nor two levels down", ::flushed(page) == 0);
  GUI::set(page, "bar", GUI::Position{20.0f, 30.0f});
  ::flushed(page);
  return status | check(
                    "unseen the node reads its parent's box",
                    ::stands(page, "door", {20.0f, 30.0f}, 200.0f));
}

Status shown(GUI::Handle page) {
  constexpr Whole LATER = 5;
  for (Whole frame = 0; frame < LATER; frame += 1) ::flushed(page);
  GUI::set(page, "bar", GUI::Visibility{true});
  ::flushed(page);
  Status status = check(
    "unseen the values stand once shown, frames later",
    ::stands(page, "door", {45.0f, 45.0f}, 80.0f) &&
      ::stands(page, "name", {46.0f, 46.0f}, 30.0f));
  GUI::set(page, "bar", GUI::Visibility{false});
  GUI::set(page, "door", GUI::Position{1.0f, 2.0f});
  ::flushed(page);
  status |= check(
    "unseen hidden and written in one frame",
    ::stands(page, "door", {20.0f, 30.0f}, 200.0f));
  GUI::set(page, "door", GUI::Extent{90.0f, 20.0f});
  GUI::set(page, "bar", GUI::Visibility{true});
  ::flushed(page);
  return status | check(
                    "unseen written and shown in one frame",
                    ::stands(page, "door", {21.0f, 32.0f}, 90.0f));
}

}  // namespace

Status unseen() {
  const String layout = LAYOUT;
  const auto page =
    GUI::load("unseen", Vector<Byte>(layout.begin(), layout.end()));
  Status status = check("unseen loads", page != GUI::NONE);
  ::flushed(page);
  status |= ::still(page);
  status |= ::shown(page);
  GUI::remove(page);
  return status;
}

#else

Status unseen() { return 0; }

#endif
