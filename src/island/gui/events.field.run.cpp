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
#include <island/gui/events.field.internal.hpp>

auto GUI::FIELD::boundary(const String &run, Whole at) -> Whole {
  if (at >= run.size()) return run.size();
  Whole before = 0;
  for (Whole next = 0; next <= at;) {
    before = next;
    UNICODE::decode(run, next);
  }
  return before;
}

auto GUI::FIELD::beside(const String &run, Whole at, Flag ahead) -> Whole {
  if (!ahead) return at > 0 ? boundary(run, at - 1) : 0;
  if (at < run.size()) UNICODE::decode(run, at);
  return at;
}

auto GUI::FIELD::letters(const String &run, Whole at) -> Whole {
  Whole count = 0;
  for (Whole next = 0; next < at && next < run.size(); count += 1)
    UNICODE::decode(run, next);
  return count;
}

auto GUI::FIELD::offset(const String &run, Whole count) -> Whole {
  Whole next = 0;
  for (; count > 0 && next < run.size(); count -= 1) UNICODE::decode(run, next);
  return next;
}
