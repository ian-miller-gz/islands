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
#include <iostream>
#include <island/input.hpp>
#include <test/chord/chord.internal.hpp>

namespace WINDOW::BACKEND {
void capture(Flag) {}
void clipboard(STRING::Hot) {}
namespace GET {
String clipboard() { return {}; }
}  // namespace GET
}  // namespace WINDOW::BACKEND

namespace {

struct Former {
  INPUT::KEYS::Action action;
  Whole codepoint;
  Flag control, shift, alt;
};

auto stood() -> Status {
  const Flag wide = sizeof(void *) == 8;
  return TEST::check(
    "an event keeps its size",
    !wide || sizeof(Former) == sizeof(INPUT::KEYS::Event));
}

auto entered() -> Status {
  using namespace INPUT::KEYS;
  const Event event = {ENTER, 0, false, false, false, {true, false, false}};
  return TEST::check(
    "an enter's modifiers make it no chorded event",
    !chorded(event) && event.chord.control && !event.pad);
}

}  // namespace

auto TEST::check(const String &name, Flag right) -> Status {
  std::cout << (right ? "PASS " : "FAIL ") << name << std::endl;
  return right ? 0 : 1;
}

int main() {
  return stood() | entered() | TEST::layouts() | TEST::signs() | TEST::page() |
         TEST::modifiers();
}
