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
#include <island/gui/tip.hpp>
#include <island/splash/splash.hpp>
#include <test/gui/gui.titled.hpp>

namespace TIP = GUI::TIP;

namespace {

constexpr STRING::Hot CHROME = "islands.splash", LINE = "Close the window";
constexpr GUI::Position SHADE = {320.0f, 40.0f};

auto said() -> String {
  const GUI::Handle chrome = GUI::GET::document(CHROME);
  if (!GUI::GET::visibility(chrome, TIP::PLATE)) return {};
  return GUI::GET::text(chrome, TIP::LABEL);
}

void rest(GUI::Position at) {
  TITLED::rest(TITLED::LOW);
  for (Whole poll = 0; poll <= TIP::REST + 1; poll += 1) TITLED::rest(at);
}

auto inside() -> Flag {
  const GUI::Handle chrome = GUI::GET::document(CHROME);
  const auto at = GUI::GET::origin(chrome, TIP::PLATE);
  const auto size = GUI::GET::measured(chrome, TIP::PLATE);
  const auto page = GUI::GET::measured(chrome, "shell");
  return size.w > 0 && at.x >= 0 && at.y >= 0 && at.x + size.w <= page.w &&
         at.y + size.h <= page.h;
}

void dress(GUI::Theme shade) {
  GUI::theme(shade);
  TITLED::fold();
}

}  // namespace

auto TITLED::hinted() -> Status {
  GUI::SAC::adopt({TIP::NAME});
  metrics(16.0f, 8.0f);
  ::rest(LEAVE);
  Status status = check("no line, no plate", ::said().empty());
  SPLASH::hint(SPLASH::Control::LEAVE, ::LINE);
  ::rest(LEAVE);
  status |= check("close says its line", ::said() == ::LINE);
  status |= check("whole in the window", ::inside());
  ::rest(::SHADE);
  status |= check("the theme's has none", ::said().empty());
  SPLASH::hint(SPLASH::Control::SHADE, "Dark");
  ::rest(::SHADE);
  status |= check("until it is given one", ::said() == "Dark");
  SPLASH::hint(SPLASH::Control::SHADE, "Light");
  TITLED::rest(::SHADE);
  TITLED::rest(::SHADE);
  status |= check("which changes while it stands", ::said() == "Light");
  ::dress(GUI::DARK);
  ::rest(LEAVE);
  status |= check("after a change of theme too", ::said() == ::LINE);
  ::dress(GUI::LIGHT);
  SPLASH::forget();
  ::rest(LEAVE);
  return status | check("forgotten at a reload", ::said().empty());
}
