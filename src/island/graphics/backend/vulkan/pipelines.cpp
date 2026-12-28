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
#include <island/graphics/backend/vulkan/state.hpp>
#include <island/graphics/backend/vulkan/pipelines.hpp>
#include <island/graphics/backend/vulkan/pipelines.builds.hpp>
#include <cstring>
#include <deque>
#include <memory>
#define LOGGER_CATEGORY "~/island/graphics/vulkan::pipelines"

#if SR_GFX_BACKEND == SR_VULKAN

using namespace GFX::BACKEND::VULKAN;

static std::deque<Pipeline> pipelines;

static auto assemble(const Descriptors &descriptors)
  -> vk::raii::PipelineLayout {
  Vector<vk::DescriptorSetLayout> handles;
  for (auto &found : descriptors.layouts) handles.push_back(*found);
  vk::PipelineLayoutCreateInfo info{
    .setLayoutCount = static_cast<uint32_t>(handles.size()),
    .pSetLayouts = handles.data()};
  return vk::raii::PipelineLayout(GFX::STATE::gpu.logical, info);
}

static void realize(
  Pipeline &entry, GFX::Shader vertex, GFX::Shader fragment, Flag deferred) {
  if (!deferred) {
    entry.handle = build(vertex, fragment, entry.layout, entry.description);
    return;
  }
  struct Stages {
    GFX::Shader vertex, fragment;
  };
  auto stages =
    std::make_shared<Stages>(std::move(vertex), std::move(fragment));
  BUILDS::order(
    [stages, &entry] {
      return build(
        stages->vertex, stages->fragment, entry.layout, entry.description);
    },
    entry.handle);
}

static auto enroll(const GFX::Pipeline &description, Flag deferred)
  -> GFX::Handle {
  auto &entry = pipelines.emplace_back();
  entry.description = description;
  auto vertex = load(description.vertex);
  auto fragment = load(description.fragment);
  entry.descriptors.initialize(description);
  entry.layout = assemble(entry.descriptors);
  if (*vertex && *fragment)
    realize(entry, std::move(vertex), std::move(fragment), deferred);
  for (auto size : description.vertex.uniforms)
    entry.uniforms.push_back(UNIFORM::create(size));
  for (auto size : description.fragment.uniforms)
    entry.uniforms.push_back(UNIFORM::create(size));
  entry.descriptors.write(description, entry.uniforms);
  LOGGER::get(LOGGER_CATEGORY)
    .debug(
      "Pipeline created: %s + %s", description.vertex.path.c_str(),
      description.fragment.path.c_str());
  return pipelines.size() - 1;
}

auto GFX::PIPELINES::create(const GFX::Pipeline &description) -> GFX::Handle {
  return ::enroll(description, false);
}

auto GFX::PIPELINES::defer(const GFX::Pipeline &description) -> GFX::Handle {
  return ::enroll(description, true);
}

void GFX::PIPELINES::write(GFX::Handle pipeline, Whole slot, const void *data) {
  auto &entry = pipelines[pipeline];
  auto &vertex = entry.description.vertex.uniforms;
  auto &fragment = entry.description.fragment.uniforms;
  auto size =
    slot < vertex.size() ? vertex[slot] : fragment[slot - vertex.size()];
  std::memcpy(entry.uniforms[slot].data, data, size);
}

void GFX::PIPELINES::destroy(GFX::Handle pipeline) {
  BUILDS::drop(pipelines[pipeline].handle);
  GFX::STATE::gpu.logical.waitIdle();
  pipelines[pipeline].close();
}

void GFX::PIPELINES::close() {
  BUILDS::close();
  for (auto &entry : pipelines) entry.close();
  pipelines.clear();
}

auto GFX::PIPELINES::GET::ready(GFX::Handle pipeline) -> Flag {
  BUILDS::advance();
  return !BUILDS::pending(pipelines[pipeline].handle);
}

auto GFX::BACKEND::VULKAN::GET::pipeline(GFX::Handle handle) -> Pipeline & {
  return pipelines[handle];
}

#endif
