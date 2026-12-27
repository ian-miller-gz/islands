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
#include <island/gui/backend/native/kinds.internal.hpp>
#include <island/gui/events.field.internal.hpp>
#include <island/graphics/text/text.hpp>
#include <algorithm>
#include <limits>

namespace NATIVE = GUI::BACKEND::NATIVE;

auto NATIVE::columned(const Node &node, const Slot &slot) -> Whole {
  constexpr Whole BOUNDLESS = std::numeric_limits<Whole>::max();
  if (node.row != KINDS::FIELD || node.properties.wrap) return BOUNDLESS;
  const Float advance = GFX::TEXT::GET::advance(lettered(node, slot));
  if (advance <= 0.0f) return BOUNDLESS;
  const Float width = slot.w - 2 * KINDS::inset(node, slot);
  return width < advance ? 1 : static_cast<Whole>(width / advance);
}

auto NATIVE::exceeds(const Node &node, const Slot &slot) -> Flag {
  const auto &run = node.properties.text;
  const Whole columns = columned(node, slot);
  return run.size() > columns && UNICODE::columns(run) > columns;
}

auto NATIVE::shifted(const Node &node, const Slot &slot) -> Whole {
  constexpr Whole MARGIN = 4;
  constexpr Whole SHARE = 4;
  if (!exceeds(node, slot)) return 0;
  const auto &properties = node.properties;
  const Whole end = UNICODE::columns(properties.text);
  const Whole columns = columned(node, slot);
  const Whole margin = std::min(MARGIN, columns / SHARE);
  const Whole at = FIELD::letters(properties.text, properties.caret);
  const Whole ahead = std::min(at + margin, end);
  const Whole least = ahead > columns ? ahead - columns : 0;
  const Whole most = std::min(at > margin ? at - margin : 0, end - columns);
  return std::clamp(slot.shift, least, most);
}

auto NATIVE::stretch(const Node &node, const Slot &slot) -> String {
  const auto &run = node.properties.text;
  const Whole from = FIELD::offset(run, slot.shift);
  const Whole to = FIELD::offset(run, slot.shift + columned(node, slot));
  return run.substr(from, to - from);
}
