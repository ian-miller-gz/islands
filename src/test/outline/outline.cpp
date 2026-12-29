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
#include <common.hpp>
#include <iostream>
#include <island/window/outline/outline.hpp>

namespace {

using WINDOW::Area;

auto check(STRING::Hot name, Flag ok) -> Status {
  std::cout << (ok ? "PASS " : "FAIL ") << name << std::endl;
  return ok ? 0 : 1;
}

constexpr Whole W = 40, H = 24;

auto within(const Area &area, Whole x, Whole y) -> Flag {
  return x >= area.x && x < area.x + area.w && y >= area.y &&
         y < area.y + area.h;
}

auto count(const Vector<Area> &areas, Whole x, Whole y) -> Whole {
  Whole found = 0;
  for (const auto &area : areas) found += within(area, x, y) ? 1 : 0;
  return found;
}

auto whole(const Vector<Area> &areas) -> Flag {
  const auto rest = WINDOW::OUTLINE::rest(areas, W, H);
  for (const auto &one : rest)
    if (one.w == 0 || one.h == 0) return false;
  for (Whole y = 0; y < H; y += 1)
    for (Whole x = 0; x < W; x += 1)
      if (count(rest, x, y) != (count(areas, x, y) > 0 ? 0 : 1)) return false;
  return true;
}

}  // namespace

auto main() -> int {
  Status status = 0;
  status |= check("no area leaves the window", whole({}));
  status |= check(
    "the whole window leaves nothing",
    WINDOW::OUTLINE::rest({{0, 0, W, H}}, W, H).empty());
  status |= check("one in the middle", whole({{10, 6, 12, 8}}));
  status |= check(
    "beams that lie shifted",
    whole({{4, 0, 20, 5}, {12, 7, 20, 5}, {1, 14, 20, 5}}));
  status |= check("two in one band", whole({{2, 3, 8, 9}, {20, 6, 8, 12}}));
  status |= check("two that overlap", whole({{2, 2, 20, 10}, {12, 6, 20, 12}}));
  status |= check("one inside another", whole({{2, 2, 30, 20}, {8, 6, 4, 4}}));
  status |= check(
    "one that leaves the window", whole({{30, 20, 30, 30}, {50, 2, 5, 5}}));
  status |=
    check("one beyond a full row", whole({{0, 4, W, 6}, {W + 10, 2, 5, 12}}));
  return status;
}
