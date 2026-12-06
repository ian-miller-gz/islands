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
#include <island/graphics/windows.internal.hpp>
#include <island/window/backend.hpp>
#include <logger.hpp>
#define LOGGER_CATEGORY "~/island/graphics::windows"

namespace {

using namespace GFX::WINDOWS::STAGES;

using GFX::WINDOWS::Entry;
using GFX::WINDOWS::held;

Vector<Entry> entries;

void made(Entry &entry, Whole window) {
  const Flag up = WINDOW::EXTRAS::open(
    window, entry.title.c_str(), entry.width, entry.height);
  entry.stage = up ? OPEN : NONE;
  if (up) return;
  LOGGER::get(LOGGER_CATEGORY)
    .warn("A further window was refused: this backend hosts one.");
}

void watched(Entry &entry, Whole window) {
  if (entry.sized) WINDOW::EXTRAS::resize(window, entry.width, entry.height);
  entry.sized = false;
  WINDOW::EXTRAS::GET::size(window, &entry.width, &entry.height);
  entry.closing = entry.closing || WINDOW::EXTRAS::GET::closing(window);
  entry.focused = WINDOW::EXTRAS::GET::focused(window);
  if (entry.raised) WINDOW::EXTRAS::raise(window);
  entry.raised = false;
}

void released(Entry &entry, Whole window) {
  WINDOW::EXTRAS::shut(window);
  entry = {};
}

}  // namespace

auto GFX::WINDOWS::held(Whole window) -> Entry * {
  const Flag known = window > FIRST && window <= entries.size();
  return known ? &entries[window - 1] : nullptr;
}

auto GFX::WINDOWS::open(STRING::Hot title, Whole width, Whole height) -> Whole {
  Whole at = 0;
  while (at < entries.size() && entries[at].stage != NONE) at += 1;
  if (at == entries.size()) entries.emplace_back();
  entries[at] = {
    .stage = ASKED,
    .title = title,
    .width = static_cast<int>(width),
    .height = static_cast<int>(height)};
  return at + 1;
}

void GFX::WINDOWS::shut(Whole window) {
  Entry *entry = held(window);
  if (entry == nullptr) return;
  if (entry->stage == ASKED) *entry = {};
  if (entry->stage == OPEN) entry->stage = RELEASED;
  if (entry->stage == STANDING) entry->stage = SHUTTING;
}

void GFX::WINDOWS::raise(Whole window) {
  if (Entry *entry = held(window)) entry->raised = true;
}

void GFX::WINDOWS::resize(Whole window, Whole width, Whole height) {
  Entry *entry = held(window);
  if (entry == nullptr || entry->stage == NONE) return;
  entry->width = static_cast<int>(width);
  entry->height = static_cast<int>(height);
  entry->sized = true;
}

void GFX::WINDOWS::pump() {
  for (Whole at = 0; at < entries.size(); at += 1) {
    Entry &entry = entries[at];
    if (entry.stage == ASKED) ::made(entry, at + 1);
    if (entry.stage == OPEN || entry.stage == STANDING)
      ::watched(entry, at + 1);
    if (entry.stage == RELEASED) ::released(entry, at + 1);
  }
}

auto GFX::WINDOWS::STAGES::count() -> Whole { return entries.size(); }

void GFX::WINDOWS::sweep() {
  for (Whole at = 0; at < entries.size(); at += 1)
    if (entries[at].stage > ASKED) WINDOW::EXTRAS::shut(at + 1);
  entries.clear();
  MAIN::hold(false);
}

#undef LOGGER_CATEGORY
