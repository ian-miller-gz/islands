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
#include <island/gui/events.internal.hpp>
#include <island/gui/backend.hpp>
#include <island/gui/sac.hpp>
#include <island/gui/tip.internal.hpp>
#include <logger.hpp>

namespace STATE = GUI::STATE;
namespace TIP = GUI::TIP;

namespace {

constexpr Float LEAD = 14.0f;

void drop(GUI::Handle document) {
  GUI::set(document, TIP::PLATE, GUI::Visibility{false});
}

void raise(
  GUI::Handle document, const String &line, GUI::Position spot,
  const String &id = {}) {
  const GUI::Extent room = GUI::BACKEND::extent(document);
  const GUI::Extent box = TIP::lay(document, line, room.w - 2 * TIP::MARGIN);
  const GUI::Position at = id.empty()
                             ? GUI::Position{spot.x + LEAD, spot.y + LEAD}
                             : TIP::seat(document, id, box, room);
  GUI::set(document, TIP::PLATE, box);
  GUI::set(
    document, TIP::PLATE,
    GUI::Position{
      GUI::fit(at.x, box.w, TIP::MARGIN, room.w - TIP::MARGIN),
      GUI::fit(at.y, box.h, TIP::MARGIN, room.h - TIP::MARGIN)});
  GUI::set(document, TIP::PLATE, GUI::Visibility{true});
}

void settle(
  TIP::Rest &rest, const GUI::Pointer &pointer, const String &target) {
  if (target != rest.topic) {
    rest.topic = target;
    rest.since = STATE::polls;
    rest.hushed = false;
  }
  if (!target.empty() && (pointer.landed || pointer.ask.asked))
    rest.hushed = true;
}

void watch(GUI::Handle document, GUI::Document &entry) {
  auto &pointer = entry.pointer;
  auto &rest = TIP::rested(document);
  const String hovered = pointer.hovered == GUI::PARENTLESS
                           ? String()
                           : entry.nodes[pointer.hovered].id;
  const String target =
    hovered.empty() ? String() : TIP::aim(document, hovered, pointer.spot.x);
  ::settle(rest, pointer, target);
  const Flag quiet =
    target.empty() || rest.hushed || STATE::polls - rest.since < TIP::REST;
  const String line = quiet ? String() : TIP::answer(document, target);
  const String keyed = TIP::due(document, entry);
  rest.pointed = !line.empty();
  if (rest.pointed) return ::raise(document, line, pointer.spot);
  if (!keyed.empty() && !TIP::pointed())
    return ::raise(document, keyed, {}, rest.reach.topic);
  ::drop(document);
}

void scold(GUI::Handle document) {
  auto &rest = TIP::rested(document);
  if (rest.told) return;
  rest.told = true;
  static const String category = "~/island/gui::";
  LOGGER::get(category + "tip")
    .error(
      "A tip plate is authored but the tip is not designated: add "
      "`tip: true` under the manifest's `gui:` block (or adopt it through "
      "GUI::SAC::adopt).");
}

}  // namespace

void GUI::TIP::tend() {
  const Flag adopted = SAC::GET::adopted(TIP::NAME);
  for (Handle document = 0; document < STATE::documents.size(); document += 1) {
    auto &entry = STATE::documents[document];
    if (!entry.live) continue;
    Whole node = PARENTLESS;
    if (find(document, TIP::PLATE, node) != 0) continue;
    if (!adopted) {
      ::scold(document);
      continue;
    }
    ::watch(document, entry);
  }
}
