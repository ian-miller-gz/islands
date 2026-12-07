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
#include <island/gui/gui.internal.hpp>

namespace {

void append(
  Vector<String> &lines, String &line, const String &token, Whole columns) {
  if (line.empty()) {
    line = token;
    return;
  }
  if (UNICODE::columns(line) + 1 + UNICODE::columns(token) <= columns) {
    line += ' ';
    line += token;
    return;
  }
  lines.push_back(line);
  line = token;
}

}  // namespace

auto GUI::fold(const String &text, Whole columns) -> Vector<String> {
  if (!columns) return {text};
  Vector<String> lines;
  String line;
  String token;
  for (const Char letter : text) {
    if (letter != ' ') {
      token += letter;
      continue;
    }
    if (!token.empty()) ::append(lines, line, token, columns);
    token.clear();
  }
  if (!token.empty()) ::append(lines, line, token, columns);
  if (!line.empty()) lines.push_back(line);
  return lines;
}
