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
#include <common.hpp>
#include <island/input.chord.hpp>
#include <test/chord/chord.internal.hpp>

namespace {

constexpr Whole EURO = 0x20AC, ACUTE = 0xE9, OGONEK = 0x105;
constexpr Whole YA = 0x44F, ZETA = 0x3B6, KHA = 0x996, SHIN = 0x5E9;
constexpr INPUT::Chord BOTH = {true, false, true};

auto alone() -> Status {
  const auto code = [](Whole place, Whole name) {
    return INPUT::CHORD::code({place, name}, {{place, name}});
  };
  return TEST::check(
    "one key alone answers by its letter, else by its place",
    code('Y', 'z') == 'Z' && code('Q', YA) == 'Q' && code('Q', ';') == 'Q');
}

auto counted(const Vector<Whole> &signs, Flag right) -> Whole {
  Whole count = 0;
  for (const Whole sign : signs) count += INPUT::CHORD::text(BOTH, sign, right);
  return count;
}

auto signs() -> Status {
  const Vector<Whole> latin = {'@', '{', EURO, ACUTE, OGONEK};
  const Vector<Whole> codes = {'i', 'I', '0', ','};
  return TEST::check(
           "a page's AltGr sign is text",
           counted(latin, true) == latin.size() &&
             counted(latin, false) == latin.size()) |
         TEST::check(
           "a page's letter under both is a chord",
           counted(codes, true) == 0 && counted(codes, false) == 0) |
         TEST::check(
           "a page's sign under Control alone is no text",
           !INPUT::CHORD::text({true, false, false}, '@', false));
}

auto letters() -> Status {
  const Vector<Whole> foreign = {YA, ZETA, KHA, SHIN};
  return TEST::check(
           "a letter of another script under both is a chord",
           counted(foreign, false) == 0) |
         TEST::check(
           "and text under the right Alt",
           counted(foreign, true) == foreign.size());
}

}  // namespace

auto TEST::page() -> Status { return ::alone() | ::signs() | ::letters(); }
