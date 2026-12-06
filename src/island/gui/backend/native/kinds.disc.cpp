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
#include <island/gui/backend/native/kinds.disc.hpp>
#include <island/gui/backend/native/kinds.internal.hpp>
#include <island/gui/backend/native/kinds.rim.hpp>
#include <island/gui/backend/native/kinds.snap.hpp>

namespace {

constexpr Whole SEATS = 5;
constexpr Float CAPS = GUI::CAPS::ROUND + GUI::CAPS::NEAR + GUI::CAPS::FAR;

auto disc(Float x, Float y, Float w, Float h, const GFX::Color &ink)
  -> GUI::Element {
  GUI::Element element = {x, y, w, h, GUI::FULL, ink};
  element.fringe = GUI::BACKEND::NATIVE::GET::pixel();
  element.caps = ::CAPS;
  return element;
}

}  // namespace

void GUI::KINDS::disc(
  const GUI::Slot &slot, const GUI::Properties &properties,
  const GFX::Color &fill, GUI::Element *elements) {
  const auto seat = BACKEND::NATIVE::snapped(slot);
  const auto band = RIM::band(properties);
  const auto out = RIM::out(properties, band);
  const Float x = seat.x - out, y = seat.y - out;
  const Float w = seat.w + 2 * out, h = seat.h + 2 * out;
  for (Whole at = 0; at < ::SEATS; at += 1) elements[at] = {};
  if (band > 0.0f) elements[0] = ::disc(x, y, w, h, RIM::ink(properties));
  elements[1] = ::disc(
    x + band, y + band, w - 2 * band, h - 2 * band, washed(properties, fill));
}
