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
#include <iostream>
#include <island/gui/tip.hpp>
#include <test/gui/gui.internal.hpp>

namespace TIP = GUI::TIP;

namespace {

constexpr Float DOORX = 120.0f;
constexpr Float DOORY = 70.0f;
constexpr Float AWAY = 400.0f;

auto look(GUI::Handle document, STRING::Hot name) -> Flag {
  const Flag shown = GUI::GET::visibility(document, TIP::PLATE);
  std::cout << "tip hush " << name << ": plate=" << shown << std::endl;
  return shown;
}

void settle(Whole count) {
  for (Whole poll = 0; poll < count; poll += 1) GUI::poll();
}

auto grown() -> GUI::Handle {
  using namespace GUI;
  Handle document = create("hushdeck");
  NODES::create(document, NODES::ROOT, "panel", "sheet");
  set(document, "sheet", Extent{640.0f, 480.0f});
  NODES::create(document, "sheet", "button", "door");
  set(document, "door", Position{60.0f, 50.0f});
  set(document, "door", Extent{120.0f, 40.0f});
  NODES::create(document, "sheet", "label", "door.hint");
  set(document, "door.hint", Text{"hushed door"});
  set(document, "door.hint", Visibility{false});
  NODES::create(document, "sheet", "panel", "tip");
  set(document, "tip", Visibility{false});
  NODES::create(document, "tip", "label", "tip.label");
  set(document, "tip.label", Position{8.0f, 6.0f});
  set(document, "tip.label", Size{16.0f});
  return document;
}

void press() {
  flick();
  settle(1);
  aim(DOORX, DOORY);
}

void back() {
  aim(AWAY, AWAY);
  settle(1);
  aim(DOORX, DOORY);
}

auto click(GUI::Handle document) -> Status {
  aim(DOORX, DOORY);
  ::settle(TIP::REST + 1);
  Status status = check("hush rested", ::look(document, "rested"));
  ::press();
  status |= check("hush pressed", !::look(document, "pressed"));
  ::settle(TIP::REST + 1);
  return status | check("hush held", !::look(document, "held"));
}

auto leave(GUI::Handle document) -> Status {
  ::back();
  ::settle(TIP::REST + 1);
  Status status = check("hush left", ::look(document, "left"));
  grip(true);
  ::settle(1);
  grip(false);
  ::settle(1);
  status |= check("hush asked", !::look(document, "asked"));
  ::back();
  ::settle(1);
  ::press();
  ::settle(TIP::REST);
  return status | check("hush early", !::look(document, "early"));
}

}  // namespace

Status hushed() {
  GUI::Handle document = ::grown();
  Status status = check("hush build", document != GUI::NONE);
  status |= check("hush place", GUI::place(document, WHOLE) == 0);
  GFX::Pass pass = {.viewport = WHOLE};
  GUI::flush(document, pass);
  status |= ::click(document);
  status |= ::leave(document);
  GUI::remove(document);
  return status;
}
