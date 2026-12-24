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

constexpr STRING::Hot SPLIT = "split";
constexpr Float PIXELS = 2.0f;
constexpr Float HALF = 0.5f;
constexpr Float PULL = 30.0f;
constexpr Float HOME = 140.0f;
constexpr GUI::Position FIRST = {120.0f, 100.0f};

auto middle() -> GUI::Position {
  const auto at = GUI::GET::origin(deck, ::SPLIT);
  const auto size = GUI::GET::measured(deck, ::SPLIT);
  return {
    (at.x + size.w * ::HALF) * ::PIXELS, (at.y + size.h * ::HALF) * ::PIXELS};
}

Status landed(STRING::Hot name, Float down) {
  Status status = check(name, GUI::GET::position(deck, ::SPLIT).y == down);
  status |= check("swift drag moved", GUI::GET::moved(deck, ::SPLIT));
  return status |
         check("swift drag is no click", !GUI::GET::clicked(deck, ::SPLIT));
}

}  // namespace

Status swift() {
  const auto from = ::middle();
  flick(from.x, from.y, from.x, from.y + ::PULL * ::PIXELS);
  step("whole");
  Status status = ::landed("one frame carries it all", ::HOME + ::PULL);
  const auto back = ::middle();
  aim(back.x, back.y);
  hold(true);
  step("grasp");
  drop(back.x, back.y - ::PULL * ::PIXELS);
  step("last");
  status |= ::landed("the release carries the rest", ::HOME);
  aim(::FIRST.x, ::FIRST.y);
  step("back");
  return status;
}
