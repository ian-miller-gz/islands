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
#include <island/gui/backend/selection.hpp>
#include <test/gui/gui.internal.hpp>

#if SR_GUI_BACKEND == SR_NATIVE
#include <island/graphics/backend/resources.hpp>
#include <island/gui/backend/native/kinds.snap.hpp>
#include <island/gui/backend/native/kinds.stroke.hpp>
#include <island/gui/backend/native/native.hpp>
#include <cmath>
#include <iterator>

namespace {

constexpr STRING::Hot HAIR = "hair";
constexpr Float QUARTER = 0.25f;
constexpr Float EPSILON = 1.0e-4f;
constexpr GUI::Position PIN[] = {{0.0f, 0.0f}, {100.0f, 0.0f}, {0.0f, 10.0f}};

auto equal(Float left, Float right) -> Flag {
  return std::abs(left - right) < ::EPSILON;
}

auto hair(GUI::Handle document) -> const GUI::Element * {
  Whole node = GUI::PARENTLESS;
  if (GUI::find(document, ::HAIR, node) != 0) return nullptr;
  const auto &chrome = GUI::BACKEND::NATIVE::mirror(document);
  return GFX::BUFFERS::GET::data<GUI::Element>(chrome.buffer) +
         chrome.slots[node].first;
}

}  // namespace

auto STROKES::joined(GUI::Handle document) -> Status {
  const Float fringe = GUI::BACKEND::NATIVE::GET::pixel();
  const auto *hair = ::hair(document);
  Status status = check(
    "strokes hair", hair != nullptr && ::equal(hair->h, fringe) &&
                      ::equal(hair->color.a, ::QUARTER));
  const auto faint = GUI::KINDS::line(
    ::PIN[0], ::PIN[1], fringe * GUI::KINDS::FAINT / 2.0f, GFX::COLORS::WHITE);
  status |= check("strokes faint", faint.w == 0.0f);
  GUI::Element pin[] = {
    GUI::KINDS::line(::PIN[0], ::PIN[1], fringe, GFX::COLORS::WHITE),
    GUI::KINDS::line(::PIN[1], ::PIN[2], fringe, GFX::COLORS::WHITE)};
  GUI::KINDS::join(pin, std::size(pin));
  const Float limit = std::sqrt(GUI::KINDS::MITER * GUI::KINDS::MITER - 1.0f);
  status |= check(
    "strokes limit",
    ::equal(std::abs(pin[0].far), limit) && pin[0].far == pin[1].near);
  return status;
}

#endif
