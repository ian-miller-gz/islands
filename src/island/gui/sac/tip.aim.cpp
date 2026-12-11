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
#include <island/gui/tip.internal.hpp>

namespace TIP = GUI::TIP;

namespace {

auto over(GUI::Handle document, const String &id, Float x) -> Flag {
  const Float left = GUI::GET::origin(document, id.c_str()).x;
  return x >= left && x < left + GUI::GET::measured(document, id.c_str()).w;
}

}  // namespace

auto GUI::TIP::aim(Handle document, const String &id, Float x) -> String {
  for (const String &cell : TIP::GET::notes(document, id + "."))
    if (::over(document, cell, x)) return cell;
  if (!TIP::GET::note(document, id.c_str()).empty()) return id;
  return GUI::GET::text(document, (id + TIP::HINT).c_str()).empty() ? String()
                                                                    : id;
}

auto GUI::TIP::answer(Handle document, const String &id) -> String {
  const String noted = TIP::GET::note(document, id.c_str());
  if (!noted.empty()) return noted;
  return String(GUI::GET::text(document, (id + TIP::HINT).c_str()));
}
