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
#include <test/gui/gui.internal.hpp>

namespace {

constexpr STRING::Hot LAYOUT =
  "panel frame x=0 y=0 w=320 h=200 z=4\n"
  "  panel veil x=20 y=20 w=200 h=120 z=1 modal=true\n"
  "    button inside x=0 y=0 w=200 h=120 text=\"inside\"\n"
  "button sibling x=60 y=40 w=80 h=30 z=5 text=\"sibling\"\n"
  "button top x=160 y=100 w=80 h=30 z=9 text=\"top\"\n";
constexpr STRING::Hot PAIR =
  "panel low x=0 y=0 w=160 h=200 z=2 modal=true\n"
  "  button lower x=20 y=20 w=80 h=30 text=\"lower\"\n"
  "panel high x=160 y=0 w=160 h=200 z=3 modal=true\n"
  "  button upper x=20 y=20 w=80 h=30 text=\"upper\"\n";
constexpr Float SCALE = 2.0f;
constexpr Float MIDDLE = 0.5f;

void seen(GUI::Handle document, STRING::Hot name) {
  GUI::poll();
  GFX::Pass pass = {.viewport = WHOLE};
  GUI::flush(document, pass);
  const auto over = GUI::GET::hover(document);
  std::cout << "layer " << name << ": hover=" << (over.empty() ? "-" : over)
            << std::endl;
}

auto loaded(STRING::Hot name, const String &layout) -> GUI::Handle {
  const auto at = GUI::load(name, Vector<Byte>(layout.begin(), layout.end()));
  GUI::place(at, WHOLE);
  ::seen(at, name);
  return at;
}

void reach(GUI::Handle document, STRING::Hot id) {
  const auto corner = GUI::GET::origin(document, id);
  const auto size = GUI::GET::measured(document, id);
  const auto x = (corner.x + size.w * ::MIDDLE) * ::SCALE;
  aim(x, (corner.y + size.h * ::MIDDLE) * ::SCALE);
  ::seen(document, id);
}

void strike(GUI::Handle document, STRING::Hot id) {
  GUI::stage(document);
  const auto refused = GUI::click(document, id) != 0;
  const auto took = GUI::GET::clicked(document, id) ? "clicked" : "missed";
  std::cout << "layer click " << id << ": " << (refused ? "refused" : took)
            << std::endl;
}

void shown(GUI::Handle document, Flag visible, STRING::Hot name) {
  GUI::set(document, "veil", GUI::Visibility{!visible});
  GUI::set(document, "veil", GUI::Visibility{visible});
  ::seen(document, name);
  ::reach(document, "sibling");
}

}  // namespace

Status layered() {
  rescale(::SCALE);
  const auto layer = ::loaded("layer", ::LAYOUT);
  Status status = check("layer load", layer != GUI::NONE);
  ::reach(layer, "sibling");
  ::reach(layer, "top");
  for (const auto id : {"sibling", "top", "inside"}) ::strike(layer, id);
  const auto pair = ::loaded("pair", ::PAIR);
  ::reach(pair, "lower");
  ::reach(pair, "upper");
  for (const auto id : {"lower", "upper"}) ::strike(pair, id);
  ::shown(layer, true, "flicker");
  ::shown(layer, false, "hidden");
  ::shown(layer, true, "shown");
  const auto cover = ::loaded("cover", "panel cover w=10 h=10 modal=true\n");
  status |= check("layer claim", GUI::claim(cover, true) == 0);
  ::strike(layer, "top");
  status |= check("layer unclaim", GUI::claim(cover, false) == 0);
  ::strike(layer, "top");
  return status;
}
