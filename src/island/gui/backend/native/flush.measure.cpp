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
#include <island/graphics/text/text.hpp>
#include <algorithm>
#include <limits>

namespace NATIVE = GUI::BACKEND::NATIVE;

auto NATIVE::lettered(const Node &node, const Slot &slot) -> Float {
  const auto size = node.properties.size;
  return (size > 0 ? size / GFX::TEXT::EM : 1.0f) * slot.scale.w;
}

static auto budget(const GUI::Node &node, const GUI::Slot &slot) -> Whole {
  const auto &properties = node.properties;
  if (properties.wrap || !GUI::KINDS::entry(node).folding)
    return properties.wrap;
  const Float advance = GFX::TEXT::GET::advance(NATIVE::lettered(node, slot));
  const Float width = slot.w - 2 * properties.pad * slot.scale.w;
  if (advance <= 0.0f || width < advance) return 1;
  return static_cast<Whole>(width / advance);
}

auto NATIVE::wrap(const Node &node, const Slot &slot) -> Vector<String> {
  const auto columns = ::budget(node, slot);
  auto lines = GUI::fold(node.properties.text, columns);
  const auto &entry = KINDS::entry(node);
  if (!entry.folding || node.properties.open || lines.size() <= 1) return lines;
  constexpr STRING::Hot MARK = " ...";
  constexpr Whole SPAN = 4;
  auto &line = lines.front();
  while (!line.empty() && UNICODE::columns(line) + SPAN > columns)
    line.pop_back();
  line += MARK;
  lines.resize(1);
  return lines;
}

auto NATIVE::columned(const Node &node, const Slot &slot) -> Whole {
  constexpr Whole BOUNDLESS = std::numeric_limits<Whole>::max();
  if (node.row != KINDS::FIELD || node.properties.wrap) return BOUNDLESS;
  const Float advance = GFX::TEXT::GET::advance(lettered(node, slot));
  if (advance <= 0.0f) return BOUNDLESS;
  const Float width = slot.w - 2 * KINDS::inset(node, slot);
  return width < advance ? 1 : static_cast<Whole>(width / advance);
}

auto NATIVE::shifted(const Node &node, const Slot &slot) -> Whole {
  constexpr Whole MARGIN = 4;
  constexpr Whole SHARE = 4;
  const Whole end = node.properties.text.size();
  const Whole columns = columned(node, slot);
  if (end <= columns) return 0;
  const Whole margin = std::min(MARGIN, columns / SHARE);
  const Whole at = std::min(Whole{node.properties.caret}, end);
  const Whole ahead = std::min(at + margin, end);
  const Whole least = ahead > columns ? ahead - columns : 0;
  const Whole most = std::min(at > margin ? at - margin : 0, end - columns);
  return std::clamp(slot.shift, least, most);
}

static auto stretch(const String &run, Whole from, Whole columns) -> String {
  constexpr unsigned char KEPT = 0xc0, INNER = 0x80;
  const auto inside = [&](Whole at) {
    return at < run.size() &&
           (static_cast<unsigned char>(run[at]) & KEPT) == INNER;
  };
  Whole to = std::min(from + columns, run.size());
  while (inside(from)) from += 1;
  while (to > from && inside(to)) to -= 1;
  return from < to ? run.substr(from, to - from) : String();
}

auto NATIVE::fold(const Node &node, const Slot &slot) -> Lines {
  Lines lines;
  if (node.properties.text.empty()) return lines;
  const Whole columns = columned(node, slot);
  if (node.properties.text.size() > columns)
    lines.rows = {::stretch(node.properties.text, slot.shift, columns)};
  else
    lines.rows = wrap(node, slot);
  lines.scale = lettered(node, slot);
  lines.step = GFX::TEXT::GET::line(lines.scale);
  lines.advance = GFX::TEXT::GET::advance(lines.scale);
  lines.columns.reserve(lines.rows.size());
  for (const auto &row : lines.rows)
    lines.columns.push_back(UNICODE::columns(row));
  return lines;
}

auto NATIVE::measure(const Node &node, const Slot &slot, Float base) -> Float {
  const auto &properties = node.properties;
  if (!KINDS::entry(node).folding || !properties.open) return base;
  const auto lines = wrap(node, slot);
  const Float grown = 2 * properties.pad * slot.scale.w +
                      GFX::TEXT::GET::line(lettered(node, slot)) *
                        static_cast<Float>(lines.size());
  return std::max(base, grown);
}
