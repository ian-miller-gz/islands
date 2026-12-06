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
#include <island/graphics/backend/vulkan/devices/internal.hpp>
#include <island/graphics/backend/vulkan/state.hpp>
#include <island/window/backend.hpp>
#define LOGGER_CATEGORY "~/island/graphics/vulkan::extras"

#if SR_GFX_BACKEND == SR_VULKAN

using namespace GFX::BACKEND::VULKAN;
namespace STAGES = GFX::WINDOWS::STAGES;

namespace {

Vector<Extra> extras;

auto fits(const vk::raii::SurfaceKHR &surface) -> Flag {
  auto &gpu = GFX::STATE::gpu;
  const auto family = static_cast<uint32_t>(gpu.family);
  if (!gpu.physical.getSurfaceSupportKHR(family, *surface)) return false;
  const auto format =
    Swapchain::select(gpu.physical.getSurfaceFormatsKHR(*surface));
  return format.format == swapchain.format.format;
}

auto build(Extra &extra, Whole window) -> Flag {
  const auto native = WINDOW::EXTRAS::SURFACE::create(*instance.handle, window);
  if (native == VK_NULL_HANDLE) return false;
  extra.surface = vk::raii::SurfaceKHR(instance.handle, native);
  if (!::fits(extra.surface)) return false;
  extra.chain.window = window;
  extra.chain.onto = *extra.surface;
  extra.chain.initialize();
  extra.chain.attach();
  for (Whole slot = 0; slot < FRAMES; slot += 1)
    extra.ready.emplace_back(
      GFX::STATE::gpu.logical, vk::SemaphoreCreateInfo{});
  return true;
}

void raze(Extra &extra) {
  extra.ready.clear();
  extra.chain.close();
  extra.surface.clear();
  extra = {};
}

void stand(Whole window) {
  if (extras.size() < window) extras.resize(window);
  const Flag built = ::build(extras[window - 1], window);
  STAGES::set(window, built ? STAGES::STANDING : STAGES::RELEASED);
  if (built) return;
  ::raze(extras[window - 1]);
  LOGGER::get(LOGGER_CATEGORY)
    .warn("A further window's surface cannot present: released.");
}

}  // namespace

auto GFX::BACKEND::VULKAN::EXTRAS::list() -> Vector<Extra> & { return extras; }

void GFX::BACKEND::VULKAN::EXTRAS::tend() {
  for (Whole window = 1; window <= STAGES::count(); window += 1) {
    const auto stage = STAGES::get(window);
    if (stage == STAGES::OPEN) ::stand(window);
    if (stage != STAGES::SHUTTING) continue;
    GFX::STATE::gpu.logical.waitIdle();
    if (window <= extras.size()) ::raze(extras[window - 1]);
    STAGES::set(window, STAGES::RELEASED);
  }
}

void GFX::BACKEND::VULKAN::EXTRAS::drop(Whole window) {
  if (window == 0 || window > extras.size()) return;
  auto &extra = extras[window - 1];
  extra.image = UNHELD;
  for (auto &ready : extra.ready)
    ready =
      vk::raii::Semaphore(GFX::STATE::gpu.logical, vk::SemaphoreCreateInfo{});
}

void GFX::BACKEND::VULKAN::EXTRAS::close() {
  for (auto &extra : extras) ::raze(extra);
  extras.clear();
}

#endif
