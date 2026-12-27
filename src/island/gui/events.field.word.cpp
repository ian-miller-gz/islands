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
#include <island/gui/events.field.internal.hpp>
#include <algorithm>

namespace {

enum Kind { BLANK, SIGN, LETTER };

struct Range {
  Whole last = 0;
  Kind kind = LETTER;
};

constexpr Range RANGES[] = {
  {' ', BLANK},     {'/', SIGN},     {'9', LETTER},    {'@', SIGN},
  {'Z', LETTER},    {'^', SIGN},     {'_', LETTER},    {'`', SIGN},
  {'z', LETTER},    {0x7F, SIGN},    {0xA0, BLANK},    {0xA9, SIGN},
  {0xAA, LETTER},   {0xB4, SIGN},    {0xB5, LETTER},   {0xB9, SIGN},
  {0xBA, LETTER},   {0xBF, SIGN},    {0xD6, LETTER},   {0xD7, SIGN},
  {0xF6, LETTER},   {0xF7, SIGN},    {0x1FFF, LETTER}, {0x200B, BLANK},
  {0x200D, LETTER}, {0x2027, SIGN},  {0x2029, BLANK},  {0x202E, SIGN},
  {0x202F, BLANK},  {0x205E, SIGN},  {0x205F, BLANK},  {0x206F, SIGN},
  {0x2FFF, LETTER}, {0x3000, BLANK}, {0x3003, SIGN}};

auto kind(Whole code) -> Kind {
  for (const auto &range : RANGES)
    if (code <= range.last) return range.kind;
  return LETTER;
}

struct Part {
  Whole from = 0, to = 0;
  Kind kind = BLANK;
};

auto stretches(const String &run) -> Vector<Part> {
  Vector<Part> parts;
  for (Whole next = 0; next < run.size();) {
    const Whole from = next;
    const Kind found = kind(UNICODE::decode(run, next));
    if (parts.empty() || parts.back().kind != found)
      parts.push_back({from, next, found});
    parts.back().to = next;
  }
  return parts;
}

}  // namespace

auto GUI::FIELD::word(const String &run, Whole at) -> std::pair<Whole, Whole> {
  at = std::min(at, run.size());
  Part found = {at, at};
  for (const auto &part : ::stretches(run))
    if (part.from <= at && at <= part.to)
      if (found.from == found.to || part.kind > found.kind) found = part;
  return {found.from, found.to};
}

auto GUI::FIELD::step(const String &run, Whole at, Flag ahead) -> Whole {
  Whole before = 0;
  for (const auto &part : ::stretches(run)) {
    if (part.kind == BLANK) continue;
    if (part.from > at && ahead) return part.from;
    if (part.from < at) before = part.from;
  }
  return ahead ? run.size() : before;
}
