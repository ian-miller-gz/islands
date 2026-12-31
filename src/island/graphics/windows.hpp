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

#include <common.hpp>
#include <island/graphics/viewports.hpp>

namespace GFX::WINDOWS {
enum Mode { WINDOWED, FULL, FIXED };
}

namespace GFX::WINDOWS::MAIN {
extern Mode mode;
extern int width;
extern int height;

extern Flag shrunk;

auto viewport() -> GFX::Viewport;

void hold(Flag on);

auto closing() -> Flag;

void shut();

auto asked() -> Flag;
}  // namespace GFX::WINDOWS::MAIN

namespace GFX::WINDOWS {

constexpr Whole FIRST = 0;

auto open(STRING::Hot title, Whole width, Whole height) -> Whole;

void shut(Whole window);

void raise(Whole window);

void resize(Whole window, Whole width, Whole height);

void pump();

void sweep();

}  // namespace GFX::WINDOWS

namespace GFX::WINDOWS::GET {

auto asked(Whole window) -> Flag;

auto standing(Whole window) -> Flag;

auto viewport(Whole window) -> GFX::Viewport;

auto closing(Whole window) -> Flag;

auto focused(Whole window) -> Flag;

}  // namespace GFX::WINDOWS::GET

namespace GFX::WINDOWS::STAGES {

enum Stage { NONE, ASKED, OPEN, STANDING, SHUTTING, RELEASED };

auto count() -> Whole;

auto get(Whole window) -> Stage;

void set(Whole window, Stage stage);

void extent(Whole window, int *width, int *height);

}  // namespace GFX::WINDOWS::STAGES
