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
#include <algorithm>
#include <island/splash/splash.hpp>
#include <test/gui/gui.titled.hpp>

namespace {

constexpr STRING::Hot CONTROLS[] = {"shade", "shrink", "swell", "leave"};
constexpr INPUT::KEYS::Event TAB = {
  .action = INPUT::KEYS::TEXT, .codepoint = INPUT::KEYS::TAB};
constexpr INPUT::KEYS::Event ENTER = {INPUT::KEYS::ENTER};

auto landed(GUI::Handle chrome) -> String {
  return String(GUI::GET::editing(chrome));
}

auto round(GUI::Handle chrome, Flag back) -> Vector<String> {
  INPUT::KEYS::Event tab = TAB;
  tab.shift = back;
  Vector<String> found;
  for (Whole at = 0; at < std::size(CONTROLS); at += 1) {
    GUI::key(chrome, tab);
    found.push_back(::landed(chrome));
  }
  return found;
}

auto walked() -> Status {
  const GUI::Handle chrome = SPLASH::ring(true);
  Vector<String> order(std::begin(CONTROLS), std::end(CONTROLS));
  Status status =
    check("Tab reaches the four", ::round(chrome, false) == order);
  GUI::key(chrome, TAB);
  status |= check(
    "and is handed back past the last",
    ::landed(chrome).empty() &&
      GUI::GET::keyed(chrome).codepoint == INPUT::KEYS::TAB);
  std::ranges::reverse(order);
  status |= check("backwards too", ::round(chrome, true) == order);
  GUI::key(chrome, TAB);
  const Whole before = TITLED::verbs.shrunk;
  GUI::stage(chrome);
  GUI::key(chrome, ENTER);
  TITLED::fold();
  return status | check("Enter minimizes", TITLED::verbs.shrunk == before + 1);
}

auto gone() -> Status {
  SPLASH::show(false);
  TITLED::fold();
  Status status =
    check("hidden, there is none", SPLASH::ring(true) == GUI::NONE);
  SPLASH::show(true);
  TITLED::fold();
  GUI::theme(GUI::DARK);
  const GUI::Handle chrome = SPLASH::ring(false);
  status |= check(
    "a change of theme brings one with nothing reached",
    chrome != GUI::NONE && ::landed(chrome).empty());
  GUI::theme(GUI::LIGHT);
  TITLED::fold();
  return status;
}

}  // namespace

auto TITLED::ringed() -> Status { return ::walked() | ::gone(); }
