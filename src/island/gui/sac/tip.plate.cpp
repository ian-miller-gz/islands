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
#include <island/graphics.hpp>
#include <island/gui/events.internal.hpp>
#include <island/gui/tip.internal.hpp>
#include <algorithm>

namespace TIP = GUI::TIP;

namespace {

auto scale(GUI::Handle document) -> Float {
  const Float size = GUI::GET::size(document, TIP::LABEL);
  return size > 0.0f ? size / GFX::TEXT::EM : 1.0f;
}

auto joined(const Vector<String> &lines, Whole from) -> String {
  String text;
  for (Whole at = from; at < lines.size(); at += 1) {
    if (!text.empty()) text += ' ';
    text += lines[at];
  }
  return text;
}

auto folded(const String &line, Whole wrap, Whole columns) -> Vector<String> {
  auto lines = GUI::fold(line, wrap);
  if (lines.empty()) return {GUI::cut(line, columns)};
  if (lines.size() > TIP::LINES) {
    lines[TIP::LINES - 1] = GUI::cut(::joined(lines, TIP::LINES - 1), wrap);
    lines.resize(TIP::LINES);
  }
  for (auto &row : lines) row = GUI::cut(row, columns);
  return lines;
}

auto shown(GUI::Handle document, const String &line, Whole columns)
  -> Vector<String> {
  const Whole wrap = GUI::GET::wrap(document, TIP::LABEL);
  if (wrap == 0 || columns < wrap) return {GUI::cut(line, columns)};
  return ::folded(line, wrap, columns);
}

auto plate(GUI::Handle document, const Vector<String> &lines) -> GUI::Extent {
  const GUI::Position rim = GUI::GET::position(document, TIP::LABEL);
  const Float size = GUI::GET::size(document, TIP::LABEL);
  const Float scale = ::scale(document);
  Whole widest = 0;
  for (const auto &row : lines) widest = std::max(widest, GUI::cells(row));
  const Whole further = lines.empty() ? 0 : lines.size() - 1;
  return {
    static_cast<Float>(widest) * GFX::TEXT::GET::advance(scale) + 2 * rim.x,
    (size > 0.0f ? size : GFX::TEXT::EM) +
      static_cast<Float>(further) * GFX::TEXT::GET::line(scale) + 2 * rim.y};
}

}  // namespace

auto GUI::TIP::lay(Handle document, const String &line, Float width) -> Extent {
  const Float rim = GUI::GET::position(document, TIP::LABEL).x;
  const Float step = GFX::TEXT::GET::advance(::scale(document));
  const auto held = ::shown(document, line, GUI::budget(width - 2 * rim, step));
  GUI::set(document, TIP::LABEL, GUI::Text{::joined(held, 0)});
  return ::plate(document, held);
}
