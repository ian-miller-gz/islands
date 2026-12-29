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
#include <island/graphics/sprites/sprites.internal.hpp>
#include <island/graphics/backend/resources.hpp>

namespace STATE = GFX::SPRITES::STATE;

auto GFX::SPRITES::ATLASES::smooth(Handle atlas) -> Status {
  if (atlas >= STATE::atlases.size()) return 1;
  if (STATE::linear == GFX::NONE)
    STATE::linear = GFX::SAMPLERS::create(GFX::SAMPLERS::LINEAR);
  STATE::atlases[atlas].smooth = true;
  return 0;
}

auto GFX::SPRITES::ATLASES::GET::sampling(Handle atlas) -> GFX::Sampling {
  const auto &record = STATE::atlases[atlas];
  return {record.texture, record.smooth ? STATE::linear : STATE::sampler};
}
