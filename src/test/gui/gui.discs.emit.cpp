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
#include <iostream>
#include <island/gui/translate.hpp>
#include <test/gui/gui.internal.hpp>

namespace {

constexpr STRING::Hot ROUND = " round=true";

auto line(const String &text, const String &id) -> String {
  const auto start = text.find(" " + id + " ");
  if (start == String::npos) return {};
  return text.substr(start, text.find('\n', start) - start);
}

}  // namespace

auto DISCS::emit(GUI::Handle document) -> Status {
  String text;
  Status status =
    check("discs emit", GUI::TRANSLATE::emit(document, text) == 0);
  for (STRING::Hot id : {"dot", "point", "flat"})
    std::cout << "discs emit " << id << ":"
              << (::line(text, id).find(::ROUND) != String::npos ? ::ROUND
                                                                 : " square")
              << std::endl;
  const auto again =
    GUI::load("discs.emit", Vector<Byte>(text.begin(), text.end()));
  String back;
  status |= check("discs reread", GUI::TRANSLATE::emit(again, back) == 0);
  status |=
    check("discs trip", ::line(back, "dot").find(::ROUND) != String::npos);
  GUI::remove(again);
  return status;
}
