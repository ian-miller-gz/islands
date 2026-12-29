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
#include <island/gui/events.internal.hpp>
#include <island/gui/backend.hpp>
#include <island/input.hpp>

namespace STATE = GUI::STATE;

auto GUI::point(Handle document, Float u, Float v, Flag down) -> Status {
  if (!live(document)) return 1;
  auto &pointer = STATE::documents[document].pointer;
  pointer.fed = true;
  const auto extent = BACKEND::extent(document);
  const Flag inside = u >= 0.0f && u < 1.0f && v >= 0.0f && v < 1.0f &&
                      extent.w > 0.0f && extent.h > 0.0f;
  point(document, u * extent.w, v * extent.h, inside, down);
  return 0;
}

auto GUI::GET::under(Float x, Float y, Handle behind) -> Flag {
  for (Handle document = 0; document < STATE::documents.size(); document += 1) {
    if (document == behind || !live(document)) continue;
    const auto &entry = STATE::documents[document];
    if (!entry.pointer.placed || entry.pointer.window != 0) continue;
    const auto &rect = entry.pointer.placement;
    const auto extent = BACKEND::extent(document);
    if (
      rect.w <= 0.0f || rect.h <= 0.0f || extent.w <= 0.0f || extent.h <= 0.0f)
      continue;
    Float px = (x - rect.x) / rect.w * extent.w;
    Float py = (y - rect.y) / rect.h * extent.h;
    GUI::fold(entry, px, py);
    if (px < 0.0f || px >= extent.w || py < 0.0f || py >= extent.h) continue;
    if (BACKEND::pick(document, {px, py}) != PARENTLESS) return true;
  }
  return false;
}

static void edge(GUI::Handle document, const GUI::Landed &at, Flag down) {
  if (!down && GUI::STATE::documents[document].pointer.down)
    GUI::point(document, at.x, at.y, at.inside, true);
  GUI::point(document, at.x, at.y, at.inside, down);
}

static void sample(GUI::Handle document, const INPUT::Pointer &pointer) {
  if (GUI::rest(document, pointer)) return;
  auto &entry = STATE::documents[document];
  entry.pointer.chord = pointer.chord;
  const auto extent = GUI::BACKEND::extent(document);
  const auto fold = GUI::land(entry, extent, pointer.x, pointer.y);
  if (pointer.rose.on && pointer.fell.on) {
    const auto &first = pointer.left ? pointer.fell : pointer.rose;
    const auto &second = pointer.left ? pointer.rose : pointer.fell;
    const auto one = GUI::land(entry, extent, first.x, first.y);
    const auto two = GUI::land(entry, extent, second.x, second.y);
    ::edge(document, one, !pointer.left);
    ::edge(document, two, pointer.left);
  } else if (pointer.rose.on || pointer.fell.on) {
    const auto &edge = pointer.rose.on ? pointer.rose : pointer.fell;
    const auto at = GUI::land(entry, extent, edge.x, edge.y);
    ::edge(document, at, pointer.left);
  } else {
    GUI::point(document, fold.x, fold.y, fold.inside, pointer.left);
  }
  GUI::sweep(
    document, fold.x, fold.y, fold.inside && (pointer.middle || pointer.right));
}

void GUI::poll() {
  STATE::polls += 1;
  const auto &pointer = INPUT::GET::pointer();
  for (auto &entry : STATE::documents) {
    if (!entry.live) continue;
    if (entry.pointer.staged) {
      entry.pointer.staged = false;
      continue;
    }
    entry.pointer.events.clear();
    entry.pointer.landed = false;
    entry.pointer.clicks.clear();
    entry.pointer.selections.clear();
    entry.pointer.activations.clear();
    entry.pointer.edits.clear();
    entry.pointer.commits.clear();
    entry.pointer.turns.clear();
    entry.pointer.moves.clear();
    entry.pointer.joins.clear();
    entry.pointer.cuts.clear();
    entry.pointer.ask = {};
    entry.pointer.turned = {};
    entry.pointer.spun = PARENTLESS;
    entry.pointer.press = {};
    entry.pointer.pressing = PARENTLESS;
    entry.pointer.lift = {};
    entry.pointer.lifting = PARENTLESS;
    entry.keyed = {};
    entry.passed = {};
  }
  lapse();
  navigate();
  const auto owners = GUI::owners(pointer);
  const Flag away =
    !GUI::stirred(pointer) && (pointer.x < 0.0f || pointer.y < 0.0f);
  for (Handle document = 0; document < STATE::documents.size(); document += 1) {
    auto &entry = STATE::documents[document];
    if (!entry.live) continue;
    const Flag pressed = owns(owners.press, document);
    const Flag owned =
      pressed || (pointer.fell.on && owns(owners.release, document));
    if (entry.pointer.holding) {
      GUI::point(
        document, entry.pointer.hold.x, entry.pointer.hold.y,
        entry.pointer.holdin, true);
    } else if (
      entry.pointer.placed && owned && entry.pointer.window == pointer.window &&
      !(away && entry.pointer.fed)) {
      ::sample(document, share(pointer, owners, document));
      if (pressed)
        roll(document, pointer.wheel, pointer.control, pointer.shift);
    } else if (
      !GUI::rest(document, pointer) && !entry.pointer.fed &&
      (entry.pointer.hovered != PARENTLESS ||
       entry.pointer.pressed != PARENTLESS || entry.pointer.down)) {
      GUI::point(document, 0.0f, 0.0f, false, false);
    }
    entry.pointer.fed = false;
  }
  bank();
  tend();
  shape();
}
