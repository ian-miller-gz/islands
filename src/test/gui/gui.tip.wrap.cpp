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

constexpr Float STEP = 8.0f;
constexpr Float LINE = 40.0f;
constexpr Whole WRAP = 60;
constexpr Float LEFT = 20.0f;
constexpr GFX::Viewport NARROW = {0.0f, 0.0f, 200.0f, 480.0f};
constexpr STRING::Hot TWICE =
  "a hint that runs past the sixty columns of the wrap and so folds onto a "
  "second line";
constexpr STRING::Hot THRICE =
  "a hint so long that two lines of sixty columns cannot hold it whole, so "
  "the second line keeps what fits and ends in the one ellipsis mark while "
  "the rest is cut away";

auto folded(GUI::Handle document) -> Vector<String> {
  return GUI::fold(
    GUI::GET::text(document, TIP::LABEL), GUI::GET::wrap(document, TIP::LABEL));
}

auto look(GUI::Handle document, STRING::Hot name) -> Whole {
  const auto box = GUI::GET::extent(document, TIP::PLATE);
  const auto shown = ::folded(document);
  std::cout << "tip wrap " << name
            << ": plate=" << GUI::GET::visibility(document, TIP::PLATE)
            << " lines=" << shown.size() << " box=" << box.w << "x" << box.h
            << std::endl;
  for (const auto &line : shown)
    std::cout << "tip wrap " << name << " | " << line << std::endl;
  return shown.size();
}

void door(GUI::Handle document, STRING::Hot id, Float y, STRING::Hot hint) {
  using namespace GUI;
  const String name = String(id) + TIP::HINT;
  NODES::create(document, "sheet", "button", id);
  set(document, id, Position{LEFT, y});
  set(document, id, Extent{100.0f, 40.0f});
  NODES::create(document, "sheet", "label", name.c_str());
  set(document, name.c_str(), Text{hint});
  set(document, name.c_str(), Visibility{false});
}

auto grown() -> GUI::Handle {
  using namespace GUI;
  Handle document = create("wrapdeck");
  NODES::create(document, NODES::ROOT, "panel", "sheet");
  set(document, "sheet", Extent{640.0f, 480.0f});
  ::door(document, "brief", 40.0f, "one short line");
  ::door(document, "twice", 120.0f, TWICE);
  ::door(document, "thrice", 200.0f, THRICE);
  NODES::create(document, "sheet", "panel", "tip");
  set(document, "tip", Visibility{false});
  NODES::create(document, "tip", "label", "tip.label");
  set(document, "tip.label", Position{8.0f, 6.0f});
  set(document, "tip.label", Size{16.0f});
  set(document, "tip.label", Wrap{WRAP});
  return document;
}

auto rest(
  GUI::Handle document, GFX::Viewport viewport, Float y, STRING::Hot name)
  -> Whole {
  GUI::place(document, viewport);
  GFX::Pass pass = {.viewport = viewport};
  GUI::flush(document, pass);
  aim(LEFT + 40.0f, y + 20.0f);
  for (Whole poll = 0; poll <= TIP::REST; poll += 1) GUI::poll();
  return ::look(document, name);
}

}  // namespace

Status wrapped() {
  metrics(LINE, STEP);
  GUI::Handle document = ::grown();
  Status status = check("wrap build", document != GUI::NONE);
  status |= check("wrap brief", ::rest(document, WHOLE, 40.0f, "brief") == 1);
  status |= check("wrap twice", ::rest(document, WHOLE, 120.0f, "twice") == 2);
  status |=
    check("wrap thrice", ::rest(document, WHOLE, 200.0f, "thrice") == 2);
  const String last = ::folded(document).back();
  status |= check("wrap cut", last.ends_with("…"));
  status |=
    check("wrap narrow", ::rest(document, NARROW, 120.0f, "narrow") == 1);
  GUI::remove(document);
  return status;
}
