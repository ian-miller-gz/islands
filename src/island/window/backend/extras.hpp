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
#pragma once

#include <common.hpp>
#include <island/graphics/backend/selection.hpp>

namespace WINDOW::BACKEND::EXTRAS {

constexpr Whole MAIN = 0;

auto open(Whole window, STRING::Hot title, int width, int height) -> Flag;

void shut(Whole window);

void raise(Whole window);

void resize(Whole window, int width, int height);

void sweep();

}  // namespace WINDOW::BACKEND::EXTRAS

namespace WINDOW::BACKEND::EXTRAS::GET {

void size(Whole window, int *width, int *height);

auto closing(Whole window) -> Flag;

auto focused(Whole window) -> Flag;

}  // namespace WINDOW::BACKEND::EXTRAS::GET

#if SR_GFX_BACKEND == SR_VULKAN
#include <vulkan/vulkan.h>
namespace WINDOW::BACKEND::EXTRAS::SURFACE {
VkSurfaceKHR create(VkInstance instance, Whole window);
}  // namespace WINDOW::BACKEND::EXTRAS::SURFACE
#endif
