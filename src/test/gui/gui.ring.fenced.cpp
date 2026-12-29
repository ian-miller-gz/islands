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
#include <filesystem>
#include <island/gui/backend/selection.hpp>
#include <test/gui/gui.internal.hpp>

#if SR_GUI_BACKEND == SR_NATIVE

namespace {

constexpr STRING::Hot SOURCE = "build/fenced.gui";
constexpr STRING::Hot LAYOUT =
  "list menu x=8 y=8 w=200 h=58 rows=4\n"
  "button one x=8 y=80 w=100 h=20\n"
  "button two x=8 y=110 w=100 h=20\n"
  "button card x=200 y=80 w=200 h=100 z=1\n"
  "  button yes x=8 y=8 w=80 h=20\n"
  "  button no x=8 y=40 w=80 h=20\n";
constexpr STRING::Hot ALONE =
  "button one x=8 y=80 w=100 h=20\n"
  "button two x=8 y=110 w=100 h=20\n";

using RING::tab;

auto held() -> Status {
  tab("menu");
  tab("one");
  Status status = check("held", GUI::ring(RING::sheet(), "card", false) == 0);
  RING::press({});
  status |= check("the control beneath is let go", RING::at(""));
  status |= check("its own first", tab("yes"));
  status |= check("its own last", tab("no"));
  status |= check("and round", tab("yes"));
  status |= check("both ways", tab("no", true));
  RING::press({INPUT::KEYS::DOWN});
  status |= check(
    "no list beneath hears an arrow",
    GUI::GET::cursor(RING::sheet(), "menu") == 0 && RING::at("no"));
  return status;
}

auto lost() -> Status {
  Status status = check("free", GUI::ring(RING::sheet(), "", true) == 0);
  GUI::edit(RING::sheet(), "one", false);
  GUI::set(RING::sheet(), "one", GUI::Visibility{false});
  RING::press({});
  status |= check("a hidden control is let go", RING::at(""));
  status |= check("TAB goes on from it", tab("two"));
  status |= check("a list by its id", GUI::edit(RING::sheet(), "menu") == 0);
  GUI::edit(RING::sheet(), "two");
  GUI::edit(RING::sheet(), "");
  return status | check("and from one let go", tab("card"));
}

auto rebuilt() -> Status {
  std::filesystem::create_directories("build");
  IO::STREAMS::Output(::SOURCE) << ::ALONE;
  Status status = check("from a file", RING::adopt(GUI::load(::SOURCE)));
  GUI::ring(RING::sheet(), "", false);
  GUI::edit(RING::sheet(), "one");
  RING::press({INPUT::KEYS::DOWN});
  status |= check("no list: an arrow leaves it reached", RING::at("one"));
  GUI::edit(RING::sheet(), "");
  GUI::theme(GUI::DARK);
  GUI::focus(RING::sheet(), true);
  status |= check("the ring outlives a rebuild", tab("two"));
  return status | check("round to one", tab("one"));
}

}  // namespace

Status RING::fenced() {
  const Status status = RING::load("fenced", ::LAYOUT);
  return status | ::held() | ::lost() | ::rebuilt();
}

#endif
