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
#pragma once
#include <island/gui/backend/native/kinds.internal.hpp>

namespace GUI::KINDS {

constexpr Float MITER = 2.0f;

constexpr Float FAINT = 1.0f / 255.0f;

struct Samples {
  Position at[SEGMENTS + 1];
  Float along[SEGMENTS + 1];
};

auto sampled(const Node &node, const Slot &slot) -> Samples;

auto reached(const Samples &samples, Float walked) -> Position;

void dashed(
  const Node &node, const Slot &slot, Float thickness, const GFX::Color &ink,
  Element *elements);

void join(Element *pieces, Whole count);

}  // namespace GUI::KINDS
