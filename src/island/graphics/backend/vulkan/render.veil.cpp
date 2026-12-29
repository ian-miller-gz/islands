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
#include <island.hpp>
#include <island/graphics/backend/vulkan/devices/internal.hpp>
#include <island/graphics/backend/vulkan/pipelines.hpp>
#include <island/graphics/backend/vulkan/render.internal.hpp>
#include <island/graphics/backend/vulkan/state.hpp>
#include <island/window/backend.hpp>

#if SR_GFX_BACKEND == SR_VULKAN

using namespace GFX::BACKEND::VULKAN;

namespace {

const String PAIR = COMMON::ASSETS::SHADERS + "veil";
constexpr uint32_t CORNERS = 3;

struct Solid {
  vk::raii::PipelineLayout layout{nullptr};
  vk::raii::Pipeline handle{nullptr};
  Flag refused = false;
};
Solid solid;

void ready() {
  if (*solid.handle || solid.refused) return;
  const auto vertex = load({.path = PAIR + ".vertex"});
  const auto fragment = load({.path = PAIR + ".fragment"});
  solid.refused = !*vertex || !*fragment;
  if (solid.refused) return;
  solid.layout = vk::raii::PipelineLayout(
    GFX::STATE::gpu.logical, vk::PipelineLayoutCreateInfo{});
  solid.handle = build(
    vertex, fragment, solid.layout, {.blend = false},
    vk::ColorComponentFlagBits::eA);
}

auto cleared(vk::Extent2D extent) -> Vector<vk::ClearRect> {
  Vector<vk::ClearRect> rects;
  for (const auto &area : WINDOW::OUTLINE::rest(
         WINDOW::GET::outline(), extent.width, extent.height)) {
    const vk::Rect2D rect{
      {static_cast<int32_t>(area.x), static_cast<int32_t>(area.y)},
      {static_cast<uint32_t>(area.w), static_cast<uint32_t>(area.h)}};
    rects.push_back({.rect = rect, .baseArrayLayer = 0, .layerCount = 1});
  }
  return rects;
}

}  // namespace

void GFX::BACKEND::VULKAN::veil(const vk::raii::CommandBuffer &commands) {
  if (!swapchain.sheer) return;
  ::ready();
  if (!*::solid.handle) return;
  const auto extent = swapchain.extent;
  commands.bindPipeline(vk::PipelineBindPoint::eGraphics, *::solid.handle);
  commands.setViewport(
    0, vk::Viewport{
         0, 0, static_cast<Float>(extent.width),
         static_cast<Float>(extent.height), 0, 1});
  commands.setScissor(0, vk::Rect2D{{0, 0}, extent});
  commands.draw(CORNERS, 1, 0, 0);
  const auto rects = ::cleared(extent);
  if (rects.empty()) return;
  commands.clearAttachments(
    vk::ClearAttachment{
      .aspectMask = vk::ImageAspectFlagBits::eColor, .colorAttachment = 0},
    rects);
}

void GFX::BACKEND::VULKAN::unveil() { ::solid = {}; }

#endif
