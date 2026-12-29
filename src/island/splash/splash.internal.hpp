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
#pragma once
#include <island/splash/splash.hpp>

namespace SPLASH {

constexpr STRING::Hot SOURCE = "islands.splash";

constexpr STRING::Hot SHELL = "shell";
constexpr STRING::Hot BAND = "band";
constexpr STRING::Hot CONTROLS = "controls";
constexpr STRING::Hot SHADE = "shade";
constexpr STRING::Hot SHRINK = "shrink";
constexpr STRING::Hot SWELL = "swell";
constexpr STRING::Hot LEAVE = "leave";

void answer(GUI::Handle chrome);

auto compose() -> GUI::Handle;

}  // namespace SPLASH
