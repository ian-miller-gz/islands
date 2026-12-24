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
#include <test/gui/gui.internal.hpp>

namespace {

GUI::Handle beneath = GUI::NONE, above = GUI::NONE;

constexpr STRING::Hot BOARD = "graph board x=0 y=0 w=320 h=200\n";
constexpr STRING::Hot FLOATING =
  "panel float x=100 y=50 w=100 h=60 claim=true\n"
  "  button act x=10 y=10 w=40 h=30 text=\"act\"\n";

constexpr Float SCALE = 2.0f;
constexpr Float NOTCH = 1.0f;
constexpr GUI::Position OPEN = {40.0f, 160.0f};
constexpr GUI::Position ACT = {260.0f, 150.0f};
constexpr GUI::Position GROUND = {360.0f, 200.0f};

auto load(STRING::Hot name, STRING::Hot layout) -> GUI::Handle {
  const String text = layout;
  const auto document = GUI::load(name, Vector<Byte>(text.begin(), text.end()));
  GUI::place(document, WHOLE);
  return document;
}

void fold() {
  GUI::poll();
  GFX::Pass pass = {.viewport = WHOLE};
  GUI::flush(::beneath, pass);
  GUI::flush(::above, pass);
}

auto held(Flag lower, Flag upper) -> Flag {
  return GUI::GET::held(::beneath) == lower && GUI::GET::held(::above) == upper;
}

Status arrival() {
  aim(::OPEN.x, ::OPEN.y);
  ::fold();
  Status status = check("board shares", GUI::GET::claimed() == GUI::NONE);
  arrive(::ACT.x, ::ACT.y);
  ::fold();
  status |= check("press on a panel is the panel's", ::held(false, true));
  status |= check("panel claims", GUI::GET::claimed() == ::above);
  drop(::ACT.x, ::ACT.y);
  ::fold();
  status |= check("panel clicked", GUI::GET::clicked(::above, "act"));
  aim(::OPEN.x, ::OPEN.y);
  ::fold();
  flick(::GROUND.x, ::GROUND.y);
  ::fold();
  return status |
         check("click on bare panel stops", !GUI::GET::pressed(::beneath));
}

Status passing() {
  aim(::OPEN.x, ::OPEN.y);
  ::fold();
  arrive(::OPEN.x, ::OPEN.y);
  ::fold();
  Status status = check("board pressed", GUI::GET::held(::beneath));
  aim(::GROUND.x, ::GROUND.y);
  ::fold();
  status |= check("drag passes under", GUI::GET::held(::beneath));
  swap(::ACT.x, ::ACT.y);
  ::fold();
  status |= check("next press is the panel's", ::held(false, true));
  drop(::OPEN.x, ::OPEN.y);
  ::fold();
  return status | check("both let go", ::held(false, false));
}

Status turned() {
  wheeled(::NOTCH, false);
  aim(::GROUND.x, ::GROUND.y);
  ::fold();
  const auto over = GUI::NGA::GET::wheel(::beneath, "board").turns;
  aim(::OPEN.x, ::OPEN.y);
  ::fold();
  const auto off = GUI::NGA::GET::wheel(::beneath, "board").turns;
  wheeled(0.0f, false);
  return check("wheel over a panel stops", over == 0.0f) |
         check("wheel off it turns", off == ::NOTCH);
}

Status shut() {
  Status status = check(
    "panel hides", GUI::set(::above, "float", GUI::Visibility{false}) == 0);
  arrive(::ACT.x, ::ACT.y);
  ::fold();
  status |= check("hidden panel claims nothing", GUI::GET::held(::beneath));
  drop(::ACT.x, ::ACT.y);
  ::fold();
  return status;
}

}  // namespace

Status plated() {
  rescale(::SCALE);
  ::beneath = ::load("beneath", ::BOARD);
  ::above = ::load("above", ::FLOATING);
  ::fold();
  return ::arrival() | ::passing() | ::turned() | ::shut();
}
