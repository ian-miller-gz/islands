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
#include <island/gui/backend/native/native.hpp>
#include <island/gui/backend/native/kinds.snap.hpp>
#include <island/graphics/backend/pipelines.hpp>
#include <island/graphics/text/text.hpp>
#include <island/graphics/camera.hpp>
#include <algorithm>
#include <cmath>

namespace NATIVE = GUI::BACKEND::NATIVE;

Whole GUI::STATE::writes = 0;
GFX::SPRITES::Handle GUI::STATE::white = GUI::UNBOUND;
Map<GUI::Handle, GUI::Chrome> NATIVE::mirrors;

auto NATIVE::mirror(Handle document) -> Chrome & { return mirrors[document]; }

void GUI::BACKEND::open() {
  constexpr Byte LIT = static_cast<Byte>(0xFF);
  if (GUI::STATE::white != GUI::UNBOUND) return;
  GUI::STATE::white = GFX::SPRITES::ATLASES::create(
    1, 1, {}, Vector<Byte>(GFX::TEXTURES::STRIDE, LIT));
}

auto NATIVE::crop(const Chrome &chrome, Whole clipper, const GFX::Pass &pass)
  -> GFX::Viewport {
  if (clipper == GUI::PARENTLESS) return GFX::UNCLIPPED;
  Float left = 0.0f, top = 0.0f;
  Float right = chrome.width, bottom = chrome.height;
  for (Whole at = clipper; at != GUI::PARENTLESS;
       at = chrome.slots[at].clipper) {
    const auto &slot = chrome.slots[at];
    left = std::max(left, NATIVE::snapped(slot.x));
    top = std::max(top, NATIVE::snapped(slot.y));
    right = std::min(right, NATIVE::snapped(slot.x + slot.w));
    bottom = std::min(bottom, NATIVE::snapped(slot.y + slot.h));
  }
  const Float scale = pass.viewport.w / chrome.width;
  const Float x = std::round(left * scale), y = std::round(top * scale);
  const Float w = std::round(right * scale) - x;
  const Float h = std::round(bottom * scale) - y;
  if (w <= 0.0f || h <= 0.0f) return {-1.0f, -1.0f, 0.0f, 0.0f};
  return {pass.viewport.x + x, pass.viewport.y + y, w, h};
}

static void draw(GUI::Chrome &chrome, const GUI::Run &run, GFX::Pass &pass) {
  pass.draws.push_back(
    {.pipeline = chrome.pipelines[run.atlas],
     .vertex = {.buffers = {chrome.buffer}},
     .fragment =
       {.samplers = {GFX::SPRITES::ATLASES::GET::sampling(run.atlas)}},
     .first = run.first * GUI::VERTICES,
     .count = run.count * GUI::VERTICES,
     .scissor = NATIVE::crop(chrome, run.clipper, pass)});
}

static void append(GUI::Document &entry, GUI::Chrome &chrome, GFX::Pass &pass) {
  if (chrome.order.empty()) return;
  const auto camera = GFX::CAMERA::orthographic(
    0.0f, chrome.width, chrome.height, 0.0f, GUI::FRONT, GUI::BACK);
  for (const auto &[atlas, pipeline] : chrome.pipelines)
    GFX::PIPELINES::write(pipeline, GUI::CAMERA, &camera);
  Whole run = 0;
  for (Whole first = 0; first < chrome.order.size();) {
    const Float z = chrome.slots[chrome.order[first]].z;
    Whole last = first;
    while (last < chrome.order.size() &&
           chrome.slots[chrome.order[last]].z == z)
      last += 1;
    for (; run < chrome.runs.size() && chrome.runs[run].z == z; run += 1)
      ::draw(chrome, chrome.runs[run], pass);
    GUI::BACKEND::NATIVE::letter(entry, chrome, pass, first, last);
    first = last;
  }
}

static void echo(
  const GUI::Document &entry, const GUI::Chrome &chrome, GFX::Pass &pass,
  Whole from) {
  const auto &echo = entry.echo;
  if (echo.w <= 0.0f || echo.h <= 0.0f || chrome.width <= 0.0f) return;
  const Float scale = pass.viewport.w / chrome.width;
  const Float dx = echo.dx * scale, dy = echo.dy * scale;
  const GFX::Viewport to = {
    pass.viewport.x + (echo.x + echo.dx) * scale,
    pass.viewport.y + (echo.y + echo.dy) * scale, echo.w * scale,
    echo.h * scale};
  const Whole end = pass.draws.size();
  for (Whole at = from; at < end; at += 1) {
    GFX::Draw copy = pass.draws[at];
    GFX::Viewport crop = to;
    if (GFX::clips(copy.scissor)) {
      const auto &own = copy.scissor;
      const Float left = std::max(to.x, own.x + dx);
      const Float top = std::max(to.y, own.y + dy);
      const Float right = std::min(to.x + to.w, own.x + own.w + dx);
      const Float bottom = std::min(to.y + to.h, own.y + own.h + dy);
      crop = right > left && bottom > top
               ? GFX::Viewport{left, top, right - left, bottom - top}
               : GFX::Viewport{-1.0f, -1.0f, 0.0f, 0.0f};
    }
    copy.scissor = crop;
    copy.dx = dx;
    copy.dy = dy;
    pass.draws.push_back(copy);
  }
}

void GUI::BACKEND::flush(Handle document, GFX::Pass &pass) {
  if (!GUI::live(document)) return;
  auto &entry = GUI::STATE::documents[document];
  auto &chrome = NATIVE::mirror(document);
  const auto scale = GFX::TEXT::GET::scale();
  const Float width = pass.viewport.w / scale;
  const Float height = pass.viewport.h / scale;
  if (
    entry.restructured || !chrome.realized || width != chrome.width ||
    height != chrome.height) {
    open();
    chrome.realized = true;
    chrome.width = width;
    chrome.height = height;
    NATIVE::compile(document, entry, chrome);
    GUI::clean(document);
  } else if (entry.dirty) {
    if (NATIVE::rewrite(document, entry, chrome) != 0)
      NATIVE::compile(document, entry, chrome);
    GUI::clean(document);
  }
  const Whole from = pass.draws.size();
  ::append(entry, chrome, pass);
  ::echo(entry, chrome, pass, from);
}

void GUI::BACKEND::forget(Handle document) { NATIVE::mirrors.erase(document); }

void GUI::BACKEND::close() { NATIVE::mirrors.clear(); }

void GUI::BACKEND::reset() {
  NATIVE::mirrors.clear();
  GUI::STATE::white = GUI::UNBOUND;
}

auto GUI::BACKEND::writes() -> Whole { return GUI::STATE::writes; }
