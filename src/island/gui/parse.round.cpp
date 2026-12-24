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
#include <island/gui/parse.internal.hpp>

namespace {

constexpr STRING::Hot MODAL = "modal", CLAIM = "claim", YIELDS = "yields";

auto field(GUI::Properties &properties, const String &key) -> Flag & {
  if (key == ::CLAIM) return properties.claim;
  if (key == ::YIELDS) return properties.yields;
  return key == ::MODAL ? properties.modal : properties.round;
}

}  // namespace

auto GUI::PARSE::flagged(const String &key) -> Flag {
  return key == ::MODAL || key == ::CLAIM || key == ::YIELDS || key == ROUND;
}

auto GUI::PARSE::flag(
  Handle document, STRING::Hot id, const String &key, const String &value)
  -> Status {
  Flag flag = false;
  Whole node = PARENTLESS;
  if (read(value, flag) != 0 || GUI::find(document, id, node) != 0) return 1;
  auto &held = ::field(STATE::documents[document].nodes[node].properties, key);
  if (held == flag) return 0;
  held = flag;
  return GUI::mark(document, node);
}

auto GUI::PARSE::flag(
  Properties &properties, const String &key, const String &value) -> Status {
  Flag flag = false;
  if (read(value, flag) != 0) return 1;
  ::field(properties, key) = flag;
  return 0;
}
