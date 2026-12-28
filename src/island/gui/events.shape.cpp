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
#include <island/window/backend.hpp>

namespace {

const Whole GRIP = GUI::BACKEND::row("grip");
const Whole DIAL = GUI::BACKEND::row("dial");

constexpr WINDOW::Shape AXES[] = {WINDOW::DOWN, WINDOW::ACROSS, WINDOW::ARROW};

Flag level = false;

auto axis(const GUI::Properties &properties) -> Whole {
  return static_cast<Whole>(properties.across) +
         static_cast<Whole>(properties.free);
}

auto wanted(const GUI::Node &node) -> WINDOW::Shape {
  if (node.row == ::GRIP) return ::AXES[::axis(node.properties)];
  if (node.row == ::DIAL) {
    if (node.properties.seated) return WINDOW::IBEAM;
    if (::level || GUI::flagged(node.properties)) return WINDOW::ARROW;
    return WINDOW::ACROSS;
  }
  return GUI::typeable(node) ? WINDOW::IBEAM : WINDOW::ARROW;
}

auto pulled(const GUI::Document &entry, Whole index) -> Flag {
  return index != GUI::PARENTLESS && entry.nodes[index].live &&
         entry.nodes[index].row == ::GRIP;
}

void grasped(GUI::Document &entry) {
  GUI::Pointer &pointer = entry.pointer;
  const Whole held =
    ::pulled(entry, pointer.pressed) ? pointer.pressed : GUI::PARENTLESS;
  if (held == pointer.grasped) return;
  pointer.grasped = held;
  if (held == GUI::PARENTLESS) return;
  const Flag asked = pointer.worn <= WINDOW::MOVE && pointer.wearer == held;
  pointer.grasp = asked ? pointer.worn : Whole(::wanted(entry.nodes[held]));
}

auto wanted(const GUI::Document &entry) -> WINDOW::Shape {
  if (entry.pointer.grasped != GUI::PARENTLESS)
    return static_cast<WINDOW::Shape>(entry.pointer.grasp);
  if (entry.pointer.worn <= WINDOW::MOVE)
    return static_cast<WINDOW::Shape>(entry.pointer.worn);
  const auto hovered = entry.pointer.hovered;
  if (hovered == GUI::PARENTLESS || !entry.nodes[hovered].live)
    return WINDOW::ARROW;
  return ::wanted(entry.nodes[hovered]);
}

}  // namespace

void GUI::shape() {
  if (carried()) return;
  WINDOW::Shape asked = WINDOW::ARROW;
  for (auto &entry : STATE::documents) {
    if (!entry.live || !entry.pointer.placed) continue;
    ::grasped(entry);
    const auto answer = ::wanted(entry);
    entry.pointer.worn = GUI::PARENTLESS;
    if (answer != WINDOW::ARROW) asked = answer;
  }
  WINDOW::shape(asked);
}

void GUI::wear(Handle document, Whole shape) {
  if (document >= STATE::documents.size() || !STATE::documents[document].live)
    return;
  Pointer &pointer = STATE::documents[document].pointer;
  pointer.worn = shape;
  pointer.wearer = pointer.hovered;
}

void GUI::level(Flag on) { ::level = on; }
