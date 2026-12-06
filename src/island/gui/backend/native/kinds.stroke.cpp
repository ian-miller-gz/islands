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
#include <island/gui/backend/native/kinds.stroke.hpp>
#include <island/gui/backend/native/kinds.snap.hpp>
#include <algorithm>
#include <cmath>

auto GUI::KINDS::line(
  GUI::Position from, GUI::Position to, Float thickness, const GFX::Color &ink)
  -> GUI::Element {
  const Float length = std::hypot(to.x - from.x, to.y - from.y);
  if (length == 0.0f) return {};
  const Float fringe = BACKEND::NATIVE::GET::pixel();
  if (thickness < fringe * FAINT) return {};
  const Float width = std::max(thickness, fringe);
  const GUI::Position axis = {
    (to.x - from.x) / length, (to.y - from.y) / length};
  const Float half = width / 2.0f;
  GFX::Color tint = ink;
  tint.a *= thickness / width;
  return {
    .x = from.x + axis.y * half,
    .y = from.y - axis.x * half,
    .w = length,
    .h = width,
    .color = tint,
    .axis = axis,
    .fringe = fringe};
}

void GUI::KINDS::stroke(
  const GUI::Node &node, const GUI::Slot &slot, GUI::Element *elements) {
  const auto &properties = node.properties;
  const Float thickness = properties.border * slot.scale.w;
  const auto ink = washed(properties, properties.color);
  if (properties.dash > 0.0f)
    return dashed(node, slot, thickness, ink, elements);
  const auto samples = sampled(node, slot);
  for (Whole at = 0; at < SEGMENTS; at += 1)
    elements[at] = line(samples.at[at], samples.at[at + 1], thickness, ink);
  join(elements, SEGMENTS);
  elements[0].caps += CAPS::NEAR;
  elements[SEGMENTS - 1].caps += CAPS::FAR;
}
