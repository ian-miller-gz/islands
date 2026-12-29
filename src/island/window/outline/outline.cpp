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
#include <algorithm>
#include <island/window/outline/outline.hpp>

namespace {

using WINDOW::Area;

auto heights(const Vector<Area> &areas, Whole h) -> Vector<Whole> {
  Vector<Whole> edges = {0, h};
  for (const auto &area : areas) {
    edges.push_back(std::min(area.y, h));
    edges.push_back(std::min(area.y + area.h, h));
  }
  std::sort(edges.begin(), edges.end());
  edges.erase(std::unique(edges.begin(), edges.end()), edges.end());
  return edges;
}

auto across(const Vector<Area> &areas, Whole top) -> Vector<Area> {
  Vector<Area> found;
  for (const auto &area : areas)
    if (area.y <= top && top < area.y + area.h) found.push_back(area);
  std::sort(found.begin(), found.end(), [](const Area &a, const Area &b) {
    return a.x < b.x;
  });
  return found;
}

}  // namespace

auto WINDOW::OUTLINE::rest(const Vector<Area> &areas, Whole w, Whole h)
  -> Vector<Area> {
  Vector<Area> left;
  const auto edges = ::heights(areas, h);
  for (Whole i = 0; i + 1 < edges.size(); i += 1) {
    const Whole top = edges[i], tall = edges[i + 1] - top;
    Whole x = 0;
    for (const auto &area : ::across(areas, top)) {
      const Whole edge = std::min(area.x, w);
      if (x < edge) left.push_back({x, top, edge - x, tall});
      x = std::min(std::max(x, area.x + area.w), w);
    }
    if (x < w) left.push_back({x, top, w - x, tall});
  }
  return left;
}
