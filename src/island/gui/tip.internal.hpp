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
#pragma once
#include <island/gui/tip.hpp>
#include <functional>
#include <map>

namespace GUI::TIP {

struct Rest {
  Whole generation = 0;
  STRING::Cold topic;
  Whole since = 0;
  Flag told = false;
  Flag hushed = false;
  std::map<String, String, std::less<>> notes;
};

auto rested(Handle document) -> Rest &;

auto lay(Handle document, const String &line, Float width) -> Extent;

auto aim(Handle document, const String &id, Float x) -> String;

auto answer(Handle document, const String &id) -> String;

void tend();

}  // namespace GUI::TIP
