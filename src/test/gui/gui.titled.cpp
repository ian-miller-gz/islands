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
#include <chrono>
#include <island/graphics/windows.hpp>
#include <island/splash/splash.hpp>
#include <island/window/backend.hpp>
#include <test/gui/gui.titled.hpp>
#include <thread>

TITLED::Verbs TITLED::verbs;

namespace {
using TITLED::click, TITLED::fold, TITLED::rest, TITLED::verbs;
using TITLED::LEAVE, TITLED::LOW, TITLED::STRIP;

GUI::Handle face = GUI::NONE;

constexpr STRING::Hot FACE =
  "panel ground x=0 y=0 w=320 h=240\n"
  "  button high x=60 y=2 w=40 h=16 text=\"high\"\n"
  "  button low x=10 y=100 w=40 h=30 text=\"low\"\n";

constexpr Float SCALE = 2.0f;
constexpr GUI::Position HIGH = {160.0f, 20.0f};
constexpr GUI::Position SHRINK = {424.0f, 40.0f}, SWELL = {504.0f, 40.0f};
constexpr auto APART = std::chrono::milliseconds(500);

Status left() {
  ::rest(::STRIP);
  arrive(::LOW.x, ::LOW.y);
  ::fold();
  Status status =
    check("strip left and face pressed in a frame", GUI::GET::held(::face));
  drop(::LOW.x, ::LOW.y);
  ::fold();
  status |= check("face clicked", GUI::GET::clicked(::face, "low"));
  ::rest(::STRIP);
  ::click(::LOW);
  status |= check("whole click in a frame", GUI::GET::clicked(::face, "low"));
  return status | check("strip carried nothing", ::verbs.carried == 0);
}

Status dragged() {
  ::rest(::STRIP);
  arrive(::STRIP.x, ::STRIP.y);
  ::fold();
  Status status = check("strip press carries", ::verbs.carried == 1);
  aim(::LOW.x, ::LOW.y);
  ::fold();
  status |= check(
    "carry stands off the strip",
    ::verbs.loosed == 0 && !GUI::GET::held(::face));
  drop(::LOW.x, ::LOW.y);
  ::fold();
  return status | check("release ends it", ::verbs.loosed == 1) |
         check("face took nothing", !GUI::GET::clicked(::face, "low"));
}

Status twice() {
  std::this_thread::sleep_for(::APART);
  CLOCK::stamp();
  ::rest(::STRIP);
  ::click(::STRIP);
  Status status = check("one click changes nothing", !::verbs.swollen);
  ::click(::STRIP);
  status |= check("double click maximizes", ::verbs.swollen);
  ::click(::STRIP);
  return status | check("again restores", !::verbs.swollen);
}

Status buttons() {
  ::rest(::LOW);
  ::click(::SHRINK);
  Status status = check("minimize", ::verbs.shrunk == 1);
  status |= check("no press beneath it", !GUI::GET::pressed(::face));
  ::rest(::LOW);
  ::click(::SWELL);
  status |= check("maximize", ::verbs.swollen);
  ::click(::SWELL);
  status |= check("restore", !::verbs.swollen);
  ::rest(::LEAVE);
  ::click(::LEAVE);
  return status | check("close", ::verbs.closed == 1);
}

Status yielded() {
  const Whole before = ::verbs.carried;
  ::rest(::LOW);
  ::click(::HIGH);
  return check("control under it clicked", GUI::GET::clicked(::face, "high")) |
         check("strip yields there", ::verbs.carried == before);
}

}  // namespace

void TITLED::fold() {
  GUI::place(::face, WHOLE);
  GUI::poll();
  GFX::Pass pass = {.viewport = WHOLE};
  GUI::flush(::face, pass);
  SPLASH::render();
}

void TITLED::rest(GUI::Position at) {
  aim(at.x, at.y);
  fold();
}

void TITLED::click(GUI::Position at) {
  aim(at.x, at.y);
  flick();
  fold();
}

Flag CARTRIDGE::splash = false;
int GFX::WINDOWS::MAIN::width = 0;
int GFX::WINDOWS::MAIN::height = 0;

void WINDOW::BACKEND::drag(Flag on) {
  (on ? ::verbs.carried : ::verbs.loosed) += 1;
}
void WINDOW::BACKEND::maximize(Flag on) { ::verbs.swollen = on; }
void WINDOW::BACKEND::minimize() { ::verbs.shrunk += 1; }
void WINDOW::BACKEND::close() { ::verbs.closed += 1; }
auto WINDOW::BACKEND::GET::maximized() -> Flag { return ::verbs.swollen; }
auto WINDOW::BACKEND::GET::fullscreen() -> Flag { return ::verbs.covering; }

auto GFX::PASSES::last() -> GFX::Pass& {
  static GFX::Pass pass;
  return pass = {.viewport = WHOLE};
}

Status titled() {
  rescale(::SCALE);
  sized(WHOLE);
  const String text = ::FACE;
  ::face = GUI::load("face", Vector<Byte>(text.begin(), text.end()));
  CARTRIDGE::splash = true;
  CLOCK::stamp();
  SPLASH::prepare();
  ::fold();
  return ::left() | ::dragged() | ::twice() | ::buttons() | ::yielded() |
         TITLED::hidden() | TITLED::covered() | TITLED::hinted() |
         TITLED::ringed();
}
