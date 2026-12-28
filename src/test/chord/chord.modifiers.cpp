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
#include <common.hpp>
#include <island/input.hpp>
#include <test/chord/chord.internal.hpp>

namespace {

constexpr INPUT::Chord ALT = {false, false, true};

auto folded() -> Status {
  INPUT::process();
  INPUT::KEYS::modify({false, true, false});
  const Flag before = INPUT::GET::chord().shift;
  INPUT::process();
  const Flag after = INPUT::GET::chord().shift;
  INPUT::KEYS::modify({});
  INPUT::process();
  return TEST::check(
    "the modifiers change at the fold",
    !before && after && !INPUT::GET::chord().shift);
}

auto dragged() -> Status {
  INPUT::POINTER::press(INPUT::POINTER::LEFT, true);
  INPUT::process();
  INPUT::KEYS::modify({false, true, false});
  INPUT::process();
  const Flag now = INPUT::GET::chord().shift;
  const Flag begun = INPUT::GET::pointer().chord.shift;
  INPUT::POINTER::press(INPUT::POINTER::LEFT, false);
  INPUT::KEYS::modify({});
  INPUT::process();
  return TEST::check(
    "a shift struck in a drag is seen, and the drag's own chord stands",
    now && !begun);
}

auto claimed() -> Status {
  INPUT::KEYS::modify(ALT);
  INPUT::process();
  INPUT::KEYS::claim(true);
  const Flag parked = !INPUT::GET::chord().alt;
  INPUT::KEYS::claim(false);
  return TEST::check("a claim answers none", parked && INPUT::GET::chord().alt);
}

auto turned() -> Status {
  INPUT::KEYS::modify(ALT);
  INPUT::POINTER::scroll(1, false, false);
  INPUT::KEYS::modify({});
  INPUT::process();
  const Flag under = INPUT::GET::pointer().alt && !INPUT::GET::chord().alt;
  INPUT::POINTER::scroll(1, false, false);
  INPUT::KEYS::modify(ALT);
  INPUT::process();
  const Flag plain = !INPUT::GET::pointer().alt && INPUT::GET::chord().alt;
  INPUT::KEYS::modify({});
  return TEST::check("a notch keeps the alt it was turned under", under) |
         TEST::check("and takes none struck after it", plain);
}

}  // namespace

auto TEST::modifiers() -> Status {
  return ::folded() | ::dragged() | ::claimed() | ::turned();
}
