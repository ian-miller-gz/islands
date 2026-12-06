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
#include <cmath>

namespace {

auto cut(GUI::Position left, GUI::Position right) -> Float {
  const Float turn = right.x * left.y - right.y * left.x;
  const Float straight = left.x * right.x + left.y * right.y;
  const Float half = std::atan2(turn, straight) / 2.0f;
  if (std::cos(half) * GUI::KINDS::MITER > 1.0f) return std::tan(half);
  const Float limit = GUI::KINDS::MITER * GUI::KINDS::MITER - 1.0f;
  return std::copysign(std::sqrt(limit), half);
}

}  // namespace

void GUI::KINDS::join(Element *pieces, Whole count) {
  Element *left = nullptr;
  for (Whole at = 0; at < count; at += 1) {
    Element &right = pieces[at];
    if (right.w <= 0.0f) continue;
    if (left != nullptr) {
      const Float cut = ::cut(left->axis, right.axis);
      left->far = cut;
      right.near = cut;
    }
    left = &right;
  }
}
