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
#include <island/input.hpp>

#if !defined(SR_PROFILE)
#error "SR_PROFILE is not defined; set it in configs/make.yaml (tokens:)."
#endif

#if SR_PROFILE == SR_DEBUG

namespace {

struct Word {
  STRING::Hot name;
  Flag INPUT::Chord::*holds;
};

constexpr Word WORDS[] = {
  {"ctrl", &INPUT::Chord::control},
  {"shift", &INPUT::Chord::shift},
  {"alt", &INPUT::Chord::alt}};

auto held(const String &name, INPUT::Chord &chord) -> Flag {
  for (const auto &word : WORDS)
    if (name == word.name) return chord.*word.holds = true;
  return false;
}

}  // namespace

void ISLAND::SHELL::chord(::SHELL::Session &session) {
  INPUT::Chord chord;
  String said;
  for (Whole index = 1; index < session.arguments.size(); index += 1) {
    const auto &name = session.arguments[index];
    if (!::held(name, chord)) return session.print("unknown chord: " + name);
    said += " " + name;
  }
  INPUT::KEYS::modify(chord);
  session.print("chord" + (said.empty() ? String(" -") : said));
}

void ISLAND::SHELL::notch(::SHELL::Session &session) {
  if (session.arguments.size() != 2)
    return session.print("usage: notch <turns>");
  const auto turns = STRING::number<Float>(session.arguments[1]);
  const auto chord = INPUT::KEYS::standing();
  INPUT::POINTER::scroll(turns, chord.control, chord.shift);
  session.print("notch " + session.arguments[1]);
}

#endif
