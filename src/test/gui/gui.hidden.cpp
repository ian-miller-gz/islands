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
#include <island/splash/splash.hpp>
#include <test/gui/gui.titled.hpp>

namespace {

constexpr Whole ALL = 2, NONE = 0;

auto answers() -> Whole {
  TITLED::verbs.swollen = false;
  const auto before = TITLED::verbs;
  TITLED::rest(TITLED::LOW);
  TITLED::click(TITLED::LEAVE);
  TITLED::rest(TITLED::LOW);
  TITLED::click(TITLED::STRIP);
  return TITLED::verbs.closed - before.closed + TITLED::verbs.carried -
         before.carried;
}

void dress(GUI::Theme shade) {
  GUI::theme(shade);
  TITLED::fold();
}

void show(Flag on) {
  SPLASH::show(on);
  TITLED::fold();
}

void cover(Flag on) {
  TITLED::verbs.covering = on;
  TITLED::fold();
}

}  // namespace

auto TITLED::hidden() -> Status {
  Status status = check("controls answer", ::answers() == ::ALL);
  ::show(false);
  status |= check("hidden ones do not", ::answers() == ::NONE);
  ::dress(GUI::DARK);
  status |= check("nor after a change of theme", ::answers() == ::NONE);
  ::dress(GUI::LIGHT);
  ::show(true);
  return status | check("shown again they do", ::answers() == ::ALL);
}

auto TITLED::covered() -> Status {
  ::cover(true);
  Status status = check("none in full screen", ::answers() == ::NONE);
  ::dress(GUI::DARK);
  status |= check("nor after a theme there", ::answers() == ::NONE);
  ::dress(GUI::LIGHT);
  ::show(false);
  ::show(true);
  status |= check("nor when asked for there", ::answers() == ::NONE);
  ::cover(false);
  return status | check("back out of it", ::answers() == ::ALL);
}
