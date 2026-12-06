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
#include <island.hpp>
#include <island/graphics/backend/passes.hpp>
#include <island/graphics/backend/vulkan/devices/internal.hpp>
#include <island/graphics/backend/vulkan/state.hpp>

#if SR_GFX_BACKEND == SR_VULKAN

using namespace GFX::BACKEND::VULKAN;

namespace {

auto drawn(Whole window) -> Flag {
  for (const auto &pass : GFX::PASSES::list())
    if (pass.window == window && pass.target == GFX::NONE) return true;
  return false;
}

auto take(Extra &extra) -> Integer {
  try {
    auto [result, image] = extra.chain.handle.acquireNextImage(
      UINT64_MAX, *extra.ready[frames.index], nullptr);
    if (result == vk::Result::eSuccess || result == vk::Result::eSuboptimalKHR)
      return static_cast<Integer>(image);
  } catch (const vk::OutOfDateKHRError &) {
  }
  extra.chain.recreate("out of date on acquire");
  return UNHELD;
}

void show(Extra &extra) {
  const auto index = static_cast<uint32_t>(extra.image);
  vk::PresentInfoKHR info{
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &(*extra.chain.semaphores[index]),
    .swapchainCount = 1,
    .pSwapchains = &(*extra.chain.handle),
    .pImageIndices = &index};
  extra.image = UNHELD;
  try {
    const auto result = GFX::STATE::gpu.queue.presentKHR(info);
    extra.chain.presented = static_cast<Integer>(index);
    if (result != vk::Result::eSuboptimalKHR) return;
  } catch (const vk::OutOfDateKHRError &) {
  }
  extra.chain.recreate("out of date on present");
}

}  // namespace

void GFX::BACKEND::VULKAN::EXTRAS::acquire() {
  auto &extras = list();
  for (Whole window = 1; window <= extras.size(); window += 1) {
    auto &extra = extras[window - 1];
    extra.image = UNHELD;
    if (!*extra.chain.handle || !::drawn(window)) continue;
    if (!extra.chain.resize()) continue;
    extra.image = ::take(extra);
  }
}

void GFX::BACKEND::VULKAN::EXTRAS::present() {
  for (auto &extra : list())
    if (extra.image != UNHELD) ::show(extra);
}

#endif
