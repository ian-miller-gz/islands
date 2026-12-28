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
#include <island/gui/events.field.internal.hpp>
#include <island/input.hpp>

namespace STATE = GUI::STATE;
namespace FIELD = GUI::FIELD;

namespace {

constexpr Whole PASTE = INPUT::BINDINGS::keys["GUI::paste"];
constexpr Whole COPY = INPUT::BINDINGS::keys["GUI::copy"];
constexpr Whole ALL = INPUT::BINDINGS::keys["GUI::all"];

auto chord(Whole codepoint, Whole bound) -> Flag {
  constexpr Whole SHIFT = 'a' - 'A';
  return codepoint == bound || codepoint == bound + SHIFT;
}

auto chorded(GUI::Handle document, Whole index, const INPUT::KEYS::Event &event)
  -> Flag {
  auto &entry = STATE::documents[document];
  if (event.alt) return (entry.passed = event, false);
  if (chord(event.codepoint, PASTE)) return FIELD::paste(document, index);
  if (chord(event.codepoint, COPY))
    FIELD::copy(document, index);
  else if (chord(event.codepoint, ALL))
    GUI::set(
      document, entry.nodes[index].id.c_str(),
      GUI::Caret{entry.nodes[index].properties.text.size(), 0});
  else
    entry.passed = event;
  return false;
}

void roam(GUI::Handle document, Whole index, const INPUT::KEYS::Event &event) {
  using namespace INPUT::KEYS;
  const auto &properties = STATE::documents[document].nodes[index].properties;
  const auto &run = properties.text;
  Whole at = properties.caret;
  const Flag ahead = event.action == RIGHT;
  if (event.action == LEFT || ahead)
    at = event.control ? FIELD::step(run, at, ahead)
                       : FIELD::beside(run, at, ahead);
  if (event.action == HOME) at = 0;
  if (event.action == END) at = run.size();
  FIELD::move(document, index, at, event.shift);
}

}  // namespace

auto GUI::FIELD::fold(
  Handle document, Whole index, const INPUT::KEYS::Event &event) -> Flag {
  using namespace INPUT::KEYS;
  if (event.action == TEXT)
    return event.control ? ::chorded(document, index, event)
                         : insert(document, index, event.codepoint);
  if (event.action == ERASE) return cut(document, index, false);
  if (event.action == DELETE) return cut(document, index, true);
  if (
    event.action == LEFT || event.action == RIGHT || event.action == HOME ||
    event.action == END)
    ::roam(document, index, event);
  return false;
}
