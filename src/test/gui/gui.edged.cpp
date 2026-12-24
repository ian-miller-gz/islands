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
#include <cmath>
#include <island/gui/backend/native/native.hpp>
#include <iostream>
#include <test/gui/gui.internal.hpp>

namespace {

namespace NATIVE = GUI::BACKEND::NATIVE;

constexpr STRING::Hot LAYOUT =
  "panel crop x=10 y=10 w=141 h=27 clip=true\n"
  "  field name x=0 y=0 w=141 h=27 border=0.5\n";

constexpr Whole LEAST = 750, MOST = 2000, STEP = 2;
constexpr Float THOUSAND = 1000.0f;
constexpr Whole PLACES = 12;
constexpr Float APART = 1.0f / 3.0f;
constexpr Whole FIRST = 1, LAST = 4;

GUI::Handle bench = GUI::NONE;

struct Span {
  Integer from = 0, to = 0;
};

auto pixels(Float at, Float run, Float scale) -> Span {
  return {
    static_cast<Integer>(std::lround(at * scale)),
    static_cast<Integer>(std::lround((at + run) * scale))};
}

auto cut(Float at, Float run) -> Span {
  return {static_cast<Integer>(at), static_cast<Integer>(at + run)};
}

auto shown(const Span &side, const Span &crop) -> Flag {
  return side.from < side.to && crop.from <= side.from && side.to <= crop.to;
}

auto framed(Float scale) -> Flag {
  GFX::Pass pass = {.viewport = WHOLE};
  GUI::flush(::bench, pass);
  Whole node = GUI::PARENTLESS;
  if (GUI::find(::bench, "name", node) != 0) return false;
  const auto &chrome = NATIVE::mirror(::bench);
  const auto &slot = chrome.slots[node];
  const auto crop = NATIVE::crop(chrome, slot.clipper, pass);
  const auto *box =
    GFX::BUFFERS::GET::data<GUI::Element>(chrome.buffer) + slot.first;
  for (Whole side = ::FIRST; side <= ::LAST; side += 1)
    if (
      !::shown(
        ::pixels(box[side].x, box[side].w, scale), ::cut(crop.x, crop.w)) ||
      !::shown(
        ::pixels(box[side].y, box[side].h, scale), ::cut(crop.y, crop.h)))
      return false;
  return true;
}

auto lost(Float scale) -> Whole {
  Whole count = 0;
  rescale(scale);
  for (Whole place = 0; place < ::PLACES; place += 1) {
    const Float at = static_cast<Float>(place) * ::APART;
    GUI::set(::bench, "crop", GUI::Position{at, at});
    count += ::framed(scale) ? 0 : 1;
  }
  return count;
}

}  // namespace

Status edged() {
  const String text = ::LAYOUT;
  ::bench = GUI::load("edged", Vector<Byte>(text.begin(), text.end()));
  GUI::place(::bench, WHOLE);
  Whole count = 0;
  for (Whole scale = ::LEAST; scale <= ::MOST; scale += ::STEP)
    count += ::lost(static_cast<Float>(scale) / ::THOUSAND);
  std::cout << "gui frames short of a side: " << count << std::endl;
  return check("frame whole at every scale", count == 0);
}
