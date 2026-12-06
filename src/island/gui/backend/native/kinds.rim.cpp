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
#include <island/gui/backend/native/kinds.internal.hpp>
#include <island/gui/backend/native/kinds.disc.hpp>
#include <island/gui/backend/native/kinds.rim.hpp>
#include <island/gui/backend/native/kinds.snap.hpp>

namespace {

constexpr Float RIM = 2.0f;

auto thinned(Float run, Float &seat) -> Float {
  namespace NATIVE = GUI::BACKEND::NATIVE;
  const Float share = NATIVE::covered(run);
  if (run <= 0.0f || share >= 1.0f) return 1.0f;
  seat = NATIVE::GET::pixel();
  return share;
}

}  // namespace

auto GUI::KINDS::RIM::ink(const GUI::Properties &properties) -> GFX::Color {
  if (!properties.reached || properties.glow.a == 0.0f) return properties.edge;
  return properties.glow;
}

auto GUI::KINDS::RIM::band(const GUI::Properties &properties) -> Float {
  namespace NATIVE = GUI::BACKEND::NATIVE;
  if (!properties.reached)
    return NATIVE::snapped(properties.border, NATIVE::HAIRLINE);
  return NATIVE::snapped(::RIM, NATIVE::HAIRLINE);
}

auto GUI::KINDS::RIM::out(const GUI::Properties &properties, Float band)
  -> Float {
  if (!properties.reached) return 0.0f;
  return band + GUI::BACKEND::NATIVE::GET::pixel();
}

void GUI::KINDS::box(
  const GUI::Slot &slot, const GUI::Properties &properties,
  const GFX::Color &fill, GUI::Element *elements) {
  if (properties.round) return disc(slot, properties, fill, elements);
  auto seat = BACKEND::NATIVE::snapped(slot);
  auto inked = washed(properties, fill);
  inked.a *= ::thinned(slot.w, seat.w) * ::thinned(slot.h, seat.h);
  const auto band = RIM::band(properties);
  const auto out = RIM::out(properties, band);
  auto edge = RIM::ink(properties);
  if (!properties.reached)
    edge.a *= BACKEND::NATIVE::covered(properties.border);
  const Float x = seat.x - out, y = seat.y - out;
  const Float w = seat.w + 2 * out, h = seat.h + 2 * out;
  elements[0] = {seat.x, seat.y, seat.w, seat.h, GUI::FULL, inked};
  elements[1] = {x, y, w, band, GUI::FULL, edge};
  elements[2] = {x, y + h - band, w, band, GUI::FULL, edge};
  elements[3] = {x, y + band, band, h - 2 * band, GUI::FULL, edge};
  elements[4] = {x + w - band, y + band, band, h - 2 * band, GUI::FULL, edge};
}
