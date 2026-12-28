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
#include <island/graphics/backend/vulkan/compute.hpp>
#include <island/graphics/backend/vulkan/pipelines.hpp>
#include <island/graphics/backend/vulkan/pipelines.builds.hpp>
#include <island/graphics/backend/vulkan/state.hpp>
#include <cstring>
#include <deque>
#include <memory>
#define LOGGER_CATEGORY "~/island/graphics/vulkan::compute"

#if SR_GFX_BACKEND == SR_VULKAN

using namespace GFX::BACKEND::VULKAN;

static std::deque<Kernel> kernels;

static auto build(const GFX::Shader &shader, const Kernel &kernel)
  -> vk::raii::Pipeline {
  vk::PipelineShaderStageCreateInfo shading{
    .stage = vk::ShaderStageFlagBits::eCompute,
    .module = *shader,
    .pName = "main"};
  vk::ComputePipelineCreateInfo info{
    .stage = shading, .layout = *kernel.layout};
  return vk::raii::Pipeline(GFX::STATE::gpu.logical, nullptr, info);
}

static void realize(Kernel &kernel, GFX::Shader shader, Flag deferred) {
  if (!deferred) {
    kernel.handle = ::build(shader, kernel);
    return;
  }
  auto stage = std::make_shared<GFX::Shader>(std::move(shader));
  BUILDS::order(
    [stage, &kernel] { return ::build(*stage, kernel); }, kernel.handle);
}

static auto enroll(const GFX::Kernel &description, Flag deferred)
  -> GFX::Handle {
  auto &kernel = kernels.emplace_back();
  kernel.description = description;
  auto shader = load(description.stage);
  reserve(kernel);
  Vector<vk::DescriptorSetLayout> handles;
  for (auto &layout : kernel.layouts) handles.push_back(*layout);
  vk::PipelineLayoutCreateInfo assembly{
    .setLayoutCount = static_cast<uint32_t>(handles.size()),
    .pSetLayouts = handles.data()};
  kernel.layout = vk::raii::PipelineLayout(GFX::STATE::gpu.logical, assembly);
  if (*shader) ::realize(kernel, std::move(shader), deferred);
  for (auto size : description.stage.uniforms)
    kernel.uniforms.push_back(UNIFORM::create(size));
  point(kernel);
  LOGGER::get(LOGGER_CATEGORY)
    .debug("Kernel created: %s", description.stage.path.c_str());
  return kernels.size() - 1;
}

auto GFX::COMPUTE::create(const GFX::Kernel &description) -> GFX::Handle {
  return ::enroll(description, false);
}

auto GFX::COMPUTE::defer(const GFX::Kernel &description) -> GFX::Handle {
  return ::enroll(description, true);
}

void GFX::COMPUTE::write(GFX::Handle kernel, Whole slot, const void *data) {
  auto &entry = kernels[kernel];
  std::memcpy(
    entry.uniforms[slot].data, data, entry.description.stage.uniforms[slot]);
}

void GFX::COMPUTE::destroy(GFX::Handle kernel) {
  BUILDS::drop(kernels[kernel].handle);
  GFX::STATE::gpu.logical.waitIdle();
  kernels[kernel].close();
}

void GFX::COMPUTE::close() {
  BUILDS::close();
  for (auto &kernel : kernels) kernel.close();
  kernels.clear();
}

auto GFX::COMPUTE::GET::ready(GFX::Handle kernel) -> Flag {
  BUILDS::advance();
  return !BUILDS::pending(kernels[kernel].handle);
}

auto GFX::BACKEND::VULKAN::GET::kernel(GFX::Handle handle) -> Kernel & {
  return kernels[handle];
}

#endif
