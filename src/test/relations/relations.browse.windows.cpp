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
#include <cartridge.hpp>

#include <iostream>

namespace {

constexpr STRING::Hot LOCAL = "file:///NUL";
constexpr STRING::Hot GONE = "C:\\islands.no.such.folder";
constexpr STRING::Hot RELATIVE = ".";

auto said(STRING::Hot name, Flag ok) -> Status {
  std::cout << (ok ? "PASS " : "FAIL ") << name << std::endl;
  return ok ? 0 : 1;
}

auto refused(STRING::Hot folder) -> Flag {
  return CARTRIDGE::reveal(folder) == CARTRIDGE::BROWSE::FOLDER;
}

}  // namespace

auto browsed() -> Status {
  return said(
           "file address refused",
           CARTRIDGE::browse(LOCAL) == CARTRIDGE::BROWSE::ADDRESS) |
         said("folder that is gone refused", refused(GONE)) |
         said("relative folder refused", refused(RELATIVE));
}
