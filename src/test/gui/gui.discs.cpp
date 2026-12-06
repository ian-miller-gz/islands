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
#include <iomanip>
#include <iostream>
#include <island/gui/backend/selection.hpp>
#include <test/gui/gui.internal.hpp>

#if SR_GUI_BACKEND == SR_NATIVE
#include <island/graphics/backend/passes.hpp>
#include <island/graphics/backend/resources.hpp>
#include <island/gui/backend/native/native.hpp>
#include <island/gui/translate.internal.hpp>

namespace {

constexpr STRING::Hot LAYOUT =
  "style plate round=true\n"
  "style square round=false\n"
  "panel dot x=8 y=8 w=12 h=12 round=true border=2\n"
  "graph board x=40 y=8 w=200 h=120\n"
  "  node point x=10 y=10 w=24 h=24 style=plate border=1\n"
  "panel flat x=8 y=40 w=12 h=12 border=2\n";

constexpr Float SIDE = 400.0f;
constexpr Whole SEATS = 5;

GUI::Handle bench = GUI::NONE;

void seats(STRING::Hot id) {
  Whole node = GUI::PARENTLESS;
  if (GUI::find(::bench, id, node) != 0) return;
  const auto &chrome = GUI::BACKEND::NATIVE::mirror(::bench);
  const auto &slot = chrome.slots[node];
  const auto *elements =
    GFX::BUFFERS::GET::data<GUI::Element>(chrome.buffer) + slot.first;
  std::cout << std::fixed << std::setprecision(2) << "discs " << id
            << ": rect=" << slot.x << "," << slot.y << " " << slot.w << "x"
            << slot.h << std::endl;
  for (Whole at = 0; at < ::SEATS; at += 1)
    std::cout << "  " << at << " " << elements[at].x << "," << elements[at].y
              << " " << elements[at].w << "x" << elements[at].h
              << " caps=" << elements[at].caps
              << " ink=" << GUI::TRANSLATE::shade(elements[at].color)
              << std::endl;
}

}  // namespace

Status inscribed() {
  const String layout = LAYOUT;
  ::bench = GUI::load("discs", Vector<Byte>(layout.begin(), layout.end()));
  Status status = check("discs load", ::bench != GUI::NONE);
  GFX::Pass pass = {.viewport = {0.0f, 0.0f, ::SIDE, ::SIDE}};
  GUI::flush(::bench, pass);
  for (STRING::Hot id : {"dot", "point", "flat"}) ::seats(id);
  status |= check(
    "discs restyle", GUI::set(::bench, "point", GUI::Style{"square"}) == 0);
  GUI::flush(::bench, pass);
  ::seats("point");
  return status | DISCS::emit(::bench);
}

#else

Status inscribed() {
  std::cout << "discs: native backend only (SR_RMLUI)" << std::endl;
  return 1;
}

#endif
