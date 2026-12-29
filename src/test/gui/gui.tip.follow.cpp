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
#include <iostream>
#include <filesystem>
#include <island/gui/backend/selection.hpp>
#include <island/gui/tip.hpp>
#include <test/gui/gui.internal.hpp>

#if SR_GUI_BACKEND == SR_NATIVE

namespace TIP = GUI::TIP;

namespace {

constexpr STRING::Hot SOURCE = "build/followed.gui";
constexpr STRING::Hot LAYOUT =
  "button one x=8 y=80 w=100 h=20\n"
  "button two x=8 y=110 w=100 h=20\n"
  "button mute x=8 y=140 w=100 h=20\n"
  "button last x=560 y=450 w=72 h=20\n"
  "panel tip z=20 visible=false\n"
  "  label tip.label size=16 x=8 y=6\n";
constexpr STRING::Hot OTHER = "build/followed.other.gui";
constexpr STRING::Hot BESIDE =
  "button far x=300 y=200 w=100 h=20\n"
  "panel tip z=20 visible=false\n"
  "  label tip.label size=16 x=8 y=6\n";
constexpr GUI::Position FAR = {350.0f, 210.0f};
constexpr GUI::Position ONE = {50.0f, 90.0f};
constexpr GUI::Position GROUND = {400.0f, 300.0f};
constexpr Float GAP = 6.0f, MARGIN = 8.0f;

void wait(Whole polls) {
  for (Whole at = 0; at < polls; at += 1) RING::press({});
}

auto says(STRING::Hot line) -> Flag {
  return GUI::GET::visibility(RING::sheet(), TIP::PLATE) &&
         GUI::GET::text(RING::sheet(), TIP::LABEL) == line;
}

auto silent() -> Flag {
  return !GUI::GET::visibility(RING::sheet(), TIP::PLATE);
}

void lay() {
  for (const STRING::Hot id : {"one", "two", "last"})
    TIP::note(RING::sheet(), id, String("about ") + id);
}

auto below(STRING::Hot id) -> Float {
  const auto document = RING::sheet();
  const Float top = GUI::GET::position(document, TIP::PLATE).y;
  const Float corner = GUI::GET::origin(document, id).y;
  if (top < corner)
    return top + GUI::GET::extent(document, TIP::PLATE).h - corner;
  return top - corner - GUI::GET::measured(document, id).h;
}

auto east(STRING::Hot id) -> Flag {
  const auto document = RING::sheet();
  const auto plate = GUI::GET::position(document, TIP::PLATE);
  const auto corner = GUI::GET::origin(document, id);
  const auto own = GUI::GET::measured(document, id);
  const Float middle =
    corner.y + (own.h - GUI::GET::extent(document, TIP::PLATE).h) / 2;
  return plate.x == corner.x + own.w + ::GAP && plate.y == middle;
}

auto stated() -> Status {
  RING::tab("one");
  ::wait(TIP::REST + 1);
  Status status = check("unstated: nothing", ::silent());
  TIP::follow(RING::sheet(), true);
  ::wait(TIP::REST);
  status |= check("a poll short of the rest", ::silent());
  ::wait(1);
  status |= check("the reached control answers", ::says("about one"));
  status |= check("under it", ::below("one") == ::GAP);
  RING::tab("two");
  status |= check("the next drops it", ::silent());
  ::wait(TIP::REST);
  status |= check("and answers after its own rest", ::says("about two"));
  RING::tab("mute");
  ::wait(TIP::REST);
  status |= check("one without a line says nothing", ::silent());
  RING::tab("last");
  ::wait(TIP::REST);
  status |= check(
    "above the last one", ::says("about last") && ::below("last") == -::GAP);
  const Float east = GUI::GET::position(RING::sheet(), TIP::PLATE).x +
                     GUI::GET::extent(RING::sheet(), TIP::PLATE).w;
  return status | check("and inside", east <= WHOLE.w - ::MARGIN);
}

auto turned() -> Status {
  GUI::focus(RING::sheet(), false);
  ::wait(1);
  Status status = check("not without the keys", ::silent());
  GUI::focus(RING::sheet(), true);
  ::wait(TIP::REST);
  status |= check("again a rest after they came", ::silent());
  ::wait(1);
  status |= check("then as before", ::says("about last"));
  aim(::ONE.x, ::ONE.y);
  ::wait(TIP::REST);
  status |= check("until the pointer has rested", ::says("about last"));
  ::wait(1);
  status |= check("which goes first", ::says("about one"));
  aim(::GROUND.x, ::GROUND.y);
  ::wait(1);
  status |= check("and leaves the keys theirs", ::says("about last"));
  RING::click(::ONE);
  ::wait(TIP::REST + 1);
  status |= check("a press says nothing", ::silent());
  RING::tab("two");
  ::wait(TIP::REST);
  return status | check("and no longer hides the keys'", ::says("about two"));
}

auto apart() -> Status {
  const auto other = GUI::load(::OTHER);
  GUI::place(other, WHOLE);
  GFX::Pass pass = {.viewport = WHOLE};
  GUI::flush(other, pass);
  TIP::note(other, "far", "about far");
  aim(::FAR.x, ::FAR.y);
  ::wait(TIP::REST + 2);
  Status status = check(
    "the pointer goes first in another document too",
    GUI::GET::visibility(other, TIP::PLATE) && ::silent());
  aim(::GROUND.x, ::GROUND.y);
  ::wait(2);
  status |= check("and there is one plate again", ::says("about two"));
  GUI::remove(other);
  return status;
}

auto sided() -> Status {
  TIP::beside(RING::sheet(), GUI::EAST);
  ::wait(1);
  Status status = check("said to stand east, it does", ::east("two"));
  for (const STRING::Hot next : {"mute", "last"}) RING::tab(next);
  ::wait(TIP::REST + 1);
  status |= check("without room there, as before", ::below("last") == -::GAP);
  TIP::beside(RING::sheet(), GUI::ABOVE);
  for (const STRING::Hot next : {"mute", "two"}) RING::tab(next, true);
  ::wait(TIP::REST + 1);
  status |= check("or above", ::below("two") == -::GAP);
  TIP::beside(RING::sheet(), GUI::EAST);
  return status;
}

auto rebuilt() -> Status {
  GUI::theme(GUI::DARK);
  GUI::focus(RING::sheet(), true);
  ::lay();
  RING::tab("one");
  ::wait(TIP::REST);
  Status status = check("it outlives a rebuild", ::says("about one"));
  status |= check("and so does its side", ::east("one"));
  TIP::follow(RING::sheet(), false);
  ::wait(1);
  return status | check("and is taken back", ::silent());
}

}  // namespace

Status pursued() {
  std::filesystem::create_directories("build");
  IO::STREAMS::Output(::SOURCE) << ::LAYOUT;
  IO::STREAMS::Output(::OTHER) << ::BESIDE;
  GUI::SAC::adopt({TIP::NAME});
  rescale(1.0f);
  metrics(16.0f, 8.0f);
  Status status = check("load", RING::adopt(GUI::load(::SOURCE)));
  GUI::ring(RING::sheet(), "", true);
  ::lay();
  return status | ::stated() | ::turned() | ::apart() | ::sided() | ::rebuilt();
}

#else

Status pursued() {
  std::cout << "follow: the bench is the native backend's" << std::endl;
  return 1;
}

#endif
