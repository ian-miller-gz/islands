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
#pragma once
#include <island/gui/nga.hpp>
#include <island/gui/stroke.hpp>
#include <functional>
#include <unordered_set>

namespace GUI::SAC::STROKE {

struct Crossed {
  auto operator()(const Cell &cell) const -> std::size_t {
    constexpr std::size_t SPREAD = 1000003;
    return std::hash<Integer>{}(cell.across) * SPREAD ^
           std::hash<Integer>{}(cell.down);
  }
};

struct Drawing {
  Whole generation = 0;
  Mode mode;
  Gesture gesture;
  Cell last;
  std::unordered_set<Cell, Crossed> ledger;
  Vector<Cell> laid;
};

auto drawing(Handle document) -> Drawing &;

auto drawings() -> Map<Handle, Drawing> &;

auto refused() -> Flag;

void tend();

void open(Handle document, Drawing &entry, const NGA::Ask &press, Whole deck);
void walk(Drawing &entry, Float x, Float y);

}  // namespace GUI::SAC::STROKE
