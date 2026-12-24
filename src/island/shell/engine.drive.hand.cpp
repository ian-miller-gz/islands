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
#include <island/shell/engine.drive.internal.hpp>
#include <generated/profile.hpp>
#include <generated/values.hpp>
#include <island/input.drop.hpp>

#if !defined(SR_PROFILE)
#error "SR_PROFILE is not defined; set it in configs/make.yaml (tokens:)."
#endif

#if SR_PROFILE == SR_DEBUG

namespace {

constexpr Float HALF = 0.5f;
constexpr Whole ACT = 2;
constexpr Whole OFFSET = 2;
constexpr Whole LEAST = 3;

constexpr STRING::Hot MOVE = "move", PRESS = "press", RELEASE = "release",
                      CLICK = "click";
constexpr STRING::Hot HAND =
  "usage: hand <id> [<x> <y>] move|press|release|click [ctrl] [shift] [alt]";
constexpr STRING::Hot FILES =
  "usage: files <id> [<x> <y>] <path> [ctrl] [shift] [alt]";

struct Reading {
  GUI::Place at;
  String act;
  INPUT::Chord chord;
};

auto chorded(::SHELL::Session &session) -> INPUT::Chord {
  INPUT::Chord chord;
  auto &given = session.arguments;
  for (; given.size() > ::LEAST; given.pop_back()) {
    if (given.back() == "ctrl")
      chord.control = true;
    else if (given.back() == "shift")
      chord.shift = true;
    else if (given.back() == "alt")
      chord.alt = true;
    else
      break;
  }
  return chord;
}

auto aimed(GUI::Handle document, const Vector<String> &given) -> GUI::Place {
  const STRING::Hot id = given[1].c_str();
  const auto corner = GUI::GET::origin(document, id);
  const auto size = GUI::GET::measured(document, id);
  const Flag stated = given.size() > ::ACT + ::OFFSET;
  const Float x = stated ? STRING::number<Float>(given[::ACT]) : 0.0f;
  const Float y = stated ? STRING::number<Float>(given[::ACT + 1]) : 0.0f;
  if (size.w <= 0.0f || size.h <= 0.0f) return {};
  return GUI::GET::place(
    document, {corner.x + size.w * ::HALF + x, corner.y + size.h * ::HALF + y});
}

auto parsed(::SHELL::Session &session, STRING::Hot usage) -> Reading {
  if (session.arguments.size() < ::LEAST)
    return session.print(usage), Reading{};
  Reading reading;
  reading.chord = ::chorded(session);
  const auto document = ISLAND::SHELL::resolve(session);
  if (document == GUI::NONE) return {};
  reading.act = session.arguments.back();
  reading.at = ::aimed(document, session.arguments);
  if (!reading.at.on)
    session.print(session.arguments[0] + " refused: " + session.arguments[1]);
  return reading;
}

void moved(const GUI::Place &at) {
  INPUT::POINTER::stand(at.window);
  INPUT::POINTER::move(at.x, at.y);
}

}  // namespace

void ISLAND::SHELL::hand(::SHELL::Session &session) {
  const Reading reading = ::parsed(session, ::HAND);
  if (!reading.at.on) return;
  const auto &act = reading.act;
  if (act != ::MOVE && act != ::PRESS && act != ::RELEASE && act != ::CLICK)
    return session.print(::HAND);
  ::moved(reading.at);
  if (act == ::PRESS || act == ::CLICK)
    INPUT::POINTER::press(INPUT::POINTER::LEFT, true, reading.chord);
  if (act == ::RELEASE || act == ::CLICK)
    INPUT::POINTER::press(INPUT::POINTER::LEFT, false);
  session.print("hand " + session.arguments[1] + " " + act);
}

void ISLAND::SHELL::files(::SHELL::Session &session) {
  const Reading reading = ::parsed(session, ::FILES);
  if (!reading.at.on) return;
  ::moved(reading.at);
  INPUT::DROP::land({reading.act}, reading.chord);
  session.print("files " + session.arguments[1]);
}

#endif
