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
#include <island/input.chord.hpp>
#include <algorithm>
#include <iterator>

namespace {

constexpr Whole CASED = 'a' - 'A';

auto letter(Whole sign) -> Flag { return sign >= 'A' && sign <= 'Z'; }

struct Script {
  Whole first = 0, last = 0;
};

constexpr Script SCRIPTS[] = {
  {0x370, 0x1CFF},  {0x1F00, 0x1FFF}, {0x2C80, 0x2DFF}, {0x3041, 0xA71F},
  {0xA800, 0xAB2F}, {0xAB70, 0xD7FF}, {0xFB13, 0xFDFF}, {0xFE70, 0xFEFE}};

auto foreign(Whole sign) -> Flag {
  return std::any_of(
    std::begin(SCRIPTS), std::end(SCRIPTS), [sign](const Script &script) {
      return sign >= script.first && sign <= script.last;
    });
}

using INPUT::CHORD::Key;

auto named(const Vector<Key> &board, Whole sign) -> Flag {
  return std::any_of(board.begin(), board.end(), [sign](const Key &key) {
    return INPUT::CHORD::capital(key.name) == sign;
  });
}

auto placed(const Key &key, const Vector<Key> &board) -> Flag {
  return !::letter(INPUT::CHORD::capital(key.name)) &&
         INPUT::CHORD::bound(key.place) && !::named(board, key.place);
}

auto answered(const Vector<Key> &board, Whole sign) -> Flag {
  return std::any_of(board.begin(), board.end(), [&](const Key &key) {
    return INPUT::CHORD::capital(key.name) == sign && !::placed(key, board);
  });
}

}  // namespace

auto INPUT::CHORD::capital(Whole sign) -> Whole {
  return sign >= 'a' && sign <= 'z' ? sign - CASED : sign;
}

auto INPUT::CHORD::bound(Whole code) -> Flag {
  return ::letter(code) || code == ',' || (code >= '1' && code <= '9');
}

auto INPUT::CHORD::code(const Key &key, const Vector<Key> &board) -> Whole {
  const Whole named = capital(key.name);
  if (::letter(named)) return named;
  if (bound(key.place) && !::answered(board, key.place)) return key.place;
  return bound(named) ? named : 0;
}

auto INPUT::CHORD::meant(Chord said, Flag control, Flag right) -> Chord {
  if (said.control && said.alt && right && !control)
    said.control = said.alt = false;
  return said;
}

auto INPUT::CHORD::text(Chord chord, Whole sign, Flag right) -> Flag {
  if (!chord.control || !chord.alt || sign == 0) return false;
  if (::foreign(sign)) return right;
  return sign != '0' && !bound(capital(sign));
}
