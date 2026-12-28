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
#include <common.hpp>
#include <common/unicode.hpp>
#include <island/input.chord.hpp>
#include <test/chord/chord.internal.hpp>

namespace {

using INPUT::CHORD::Key;

constexpr STRING::Hot PLACES =
  "QWERTYUIOP[]ASDFGHJKL;'ZXCVBNM,./1234567890-=`\\";
constexpr Char NONE = '-';

struct Layout {
  STRING::Hot name, bears, codes;
};

constexpr Layout LAYOUTS[] = {
  {"US", "qwertyuiop[]asdfghjkl;'zxcvbnm,./1234567890-=`\\",
   "QWERTYUIOP--ASDFGHJKL--ZXCVBNM,--123456789-----"},
  {"German", "qwertzuiopü+asdfghjklöäyxcvbnm,.-1234567890ß  #",
   "QWERTZUIOP--ASDFGHJKL--YXCVBNM,--123456789-----"},
  {"French", "azertyuiop $qsdfghjklmùwxcvbn,;:!&é\"'(-è_çà)=²*",
   "AZERTYUIOP--QSDFGHJKLM-WXCVBN,---123456789-----"},
  {"Dvorak", "',.pyfgcrl/=aoeuidhtns-;qjkxbmwvz1234567890[]`\\",
   "-,-PYFGCRL--AOEUIDHTNS--QJKXBMWVZ123456789-----"},
  {"Turkish", "qwertyuıopğüasdfghjklşizxcvbnmöç.1234567890*-\",",
   "QWERTYU-OP--ASDFGHJKL-IZXCVBNM---123456789----,"},
  {"Turkmen", "äwertyuiopňöasdfghjkl;'züçýbnm,./1234567890-=žş",
   "QWERTYUIOP--ASDFGHJKL--ZXCVBNM,--123456789-----"},
  {"Esperanto", "ŝĝertŭuiopĵĥasdfghjkl;'zĉcvbnm,./1234567890-=`\\",
   "QWERTYUIOP--ASDFGHJKL--ZXCVBNM,--123456789-----"},
  {"Azerbaijani", "qüertyuiopöğasdfghjklıəzxcvbnmçş.1234567890-=`\\",
   "QWERTYUIOP--ASDFGHJKL--ZXCVBNM,--123456789-----"},
  {"Russian", "йцукенгшщзхъфывапролджэячсмитьбю.1234567890-=ё\\",
   "QWERTYUIOP--ASDFGHJKL--ZXCVBNM,--123456789-----"},
  {"Bulgarian", ",уеишщксдзц;ьяаожгтнвмчюйъэфхпрлб1234567890-.(„",
   "QWERTYUIOP--ASDFGHJKL--ZXCVBNM,--123456789-----"},
  {"Kazakh", "йцукенгшщзхъфывапролджэячсмитьбю№\"әіңғ,.үұқөһ(\\",
   "QWERTYUIOP--ASDFGHJKL--ZXCVBNM,--123456789-----"},
  {"Greek", ";ςερτυθιοπ[]ασδφγηξκλ 'ζχψωβνμ,./1234567890-=`\\",
   "QWERTYUIOP--ASDFGHJKL--ZXCVBNM,--123456789-----"},
  {"Bangla", "ৌৈাীূবহগদজড়োে্িুপরকতচটzংমনবলস,.য়১২৩৪৫৬৭৮৯০-ঋ \\",
   "QWERTYUIOP--ASDFGHJKL--ZXCVBNM,--123456789-----"},
  {"Czech", "qwertzuiopú)asdfghjklů§yxcvbnm,.-+ěščřžýáíé= ; ",
   "QWERTZUIOP--ASDFGHJKL--YXCVBNM,--123456789-----"}};

auto board(const Layout &layout) -> Vector<Key> {
  const String places = PLACES, bears = layout.bears;
  Vector<Key> keys;
  Whole index = 0;
  for (const Char place : places) {
    const Whole sign = UNICODE::decode(bears, index);
    keys.push_back({static_cast<unsigned char>(place), sign == ' ' ? 0 : sign});
  }
  return keys;
}

auto spelled(const Vector<Key> &keys) -> String {
  String codes;
  for (const Key &key : keys) {
    const Whole code = INPUT::CHORD::code(key, keys);
    codes += code == 0 ? NONE : static_cast<Char>(code);
  }
  return codes;
}

}  // namespace

auto TEST::layouts() -> Status {
  Status status = 0;
  for (const Layout &layout : LAYOUTS)
    status |= check(
      String("layout ") + layout.name,
      ::spelled(::board(layout)) == layout.codes);
  return status;
}
