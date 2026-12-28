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
#include <iostream>
#include <test/gui/gui.run.hpp>

namespace {

struct Case {
  STRING::Hot name, run;
  Float at;
};

constexpr Case CASES[] = {
  {"digits", "take12 b", 1.0f},       {"low line", "a take_two", 4.0f},
  {"no-break", "un\u00A0deux", 1.0f}, {"wide blank", "一二\u3000三", 1.0f},
  {"quotes", "“mot” b", 2.0f},        {"dash", "un—deux", 1.0f}};

auto activating() -> Flag {
  for (const auto &event : GUI::GET::events(RUN::sheet()))
    if (event.kind == GUI::Event::ACTIVATED) return true;
  return GUI::GET::activated(RUN::sheet(), "name");
}

}  // namespace

void kinds() {
  for (const auto &one : ::CASES) {
    RUN::write(one.run);
    RUN::rest();
    RUN::twice(one.name, one.at);
  }
  RUN::rest();
  RUN::click(1.0f);
  RUN::click(1.0f);
  std::cout << "word activates: " << (::activating() ? "yes" : "no")
            << std::endl;
}
