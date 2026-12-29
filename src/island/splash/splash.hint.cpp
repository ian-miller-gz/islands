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
#include <island/splash/splash.internal.hpp>
#include <algorithm>
#include <array>
#include <island/gui/roster.hpp>
#include <island/gui/tip.hpp>

namespace TIP = GUI::TIP;

namespace {

constexpr STRING::Hot CONTROLS[] = {
  SPLASH::SHADE, SPLASH::SHRINK, SPLASH::SWELL, SPLASH::LEAVE};

constexpr STRING::Hot PAPER = "sheet", INK = "ink";
constexpr GUI::Position PAD = {10.0f, 7.0f};
constexpr Float SIZE = 14.0f, ABOVE = 20.0f;
constexpr Whole WRAP = 48;

std::array<String, std::size(CONTROLS)> lines;

void hang(GUI::Handle chrome) {
  using namespace GUI;
  NODES::create(chrome, SPLASH::SHELL, "panel", TIP::PLATE);
  set(chrome, TIP::PLATE, Style{PAPER});
  set(chrome, TIP::PLATE, Depth{ABOVE});
  set(chrome, TIP::PLATE, Visibility{false});
  NODES::create(chrome, TIP::PLATE, "label", TIP::LABEL);
  set(chrome, TIP::LABEL, Style{INK});
  set(chrome, TIP::LABEL, Size{SIZE});
  set(chrome, TIP::LABEL, Wrap{WRAP});
  set(chrome, TIP::LABEL, PAD);
}

}  // namespace

void SPLASH::hint(Control control, const String &line) {
  ::lines[static_cast<Whole>(control)] = line;
}

void SPLASH::forget() { ::lines.fill({}); }

void SPLASH::answer(GUI::Handle chrome) {
  const Flag hung = !GUI::GET::entry(chrome, TIP::PLATE).id.empty();
  if (!hung && std::ranges::all_of(::lines, &String::empty)) return;
  if (!hung) ::hang(chrome);
  for (Whole at = 0; at < std::size(::CONTROLS); at += 1)
    TIP::note(chrome, ::CONTROLS[at], ::lines[at]);
}
