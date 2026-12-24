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

#include <island/gui/gui.hpp>

namespace GUI {

struct Entry {
  STRING::Cold id;
  STRING::Cold kind;
  STRING::Cold parent;
  STRING::Cold style;
  Flag shown = false;
  Flag drawn = false;
  Float depth = 0.0f;
  Position origin;
  Extent measured;
};

struct Look {
  Properties properties;
  STRING::Cold style;
  STRING::Cold under;
  Vector<const STRING::Cold *> worn;
};

auto put(Handle document, STRING::Hot id, const Look &look) -> Status;

auto restyle(
  Handle document, STRING::Hot style, STRING::Hot key, STRING::Hot value)
  -> Status;

}  // namespace GUI

namespace GUI::GET {

auto roster(Handle document) -> Vector<Entry>;

auto entry(Handle document, STRING::Hot id) -> Entry;

auto look(Handle document, STRING::Hot id) -> Look;

auto stack(Handle document, Position point) -> Vector<Entry>;

auto stated(Handle document, STRING::Hot style) -> Vector<STRING::Cold>;

auto authored(Handle document, STRING::Hot style, STRING::Hot key)
  -> STRING::Cold;

}  // namespace GUI::GET
