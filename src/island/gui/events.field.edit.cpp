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
#include <algorithm>

namespace {

auto held(GUI::Handle document, Whole index) -> const GUI::Properties & {
  return GUI::STATE::documents[document].nodes[index].properties;
}

void splice(
  GUI::Handle document, Whole index, const String &text, Whole first,
  Whole last) {
  const auto id = GUI::STATE::documents[document].nodes[index].id;
  String run = held(document, index).text;
  run.replace(first, last - first, text);
  const Whole landed = first + text.size();
  GUI::set(document, id.c_str(), GUI::Text{run});
  GUI::set(document, id.c_str(), GUI::Caret{landed, landed});
}

auto clean(const String &run) -> String {
  String kept;
  for (Whole next = 0; next < run.size();) {
    const Whole from = next;
    const Whole code = UNICODE::decode(run, next);
    const String letter = run.substr(from, next - from);
    if (!UNICODE::control(code) && UNICODE::encode(code) == letter)
      kept += letter;
  }
  return kept;
}

}  // namespace

auto GUI::FIELD::span(const Properties &properties) -> std::pair<Whole, Whole> {
  return std::minmax({properties.caret, properties.selection});
}

auto GUI::FIELD::insert(Handle document, Whole index, Whole codepoint) -> Flag {
  if (UNICODE::control(codepoint)) return false;
  const auto [first, last] = span(::held(document, index));
  ::splice(document, index, UNICODE::encode(codepoint), first, last);
  return true;
}

auto GUI::FIELD::cut(Handle document, Whole index, Flag ahead) -> Flag {
  const auto &properties = ::held(document, index);
  auto [first, last] = span(properties);
  if (first == last)
    (ahead ? last : first) = beside(properties.text, first, ahead);
  if (first == last) return false;
  ::splice(document, index, {}, first, last);
  return true;
}

void GUI::FIELD::move(Handle document, Whole index, Whole landed, Flag shift) {
  const auto &node = STATE::documents[document].nodes[index];
  const auto from = shift ? node.properties.selection : landed;
  GUI::set(document, node.id.c_str(), Caret{landed, from});
}

auto GUI::FIELD::paste(Handle document, Whole index) -> Flag {
  const String kept = ::clean(INPUT::CLIPBOARD::read());
  if (kept.empty()) return false;
  const auto [first, last] = span(::held(document, index));
  ::splice(document, index, kept, first, last);
  return true;
}

void GUI::FIELD::copy(Handle document, Whole index) {
  const auto &properties = ::held(document, index);
  const auto [first, last] = span(properties);
  if (first == last) return;
  INPUT::CLIPBOARD::write(properties.text.substr(first, last - first));
}
