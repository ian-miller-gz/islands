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
#pragma once

#include <island/gui/sac.selection.hpp>
#include <island/gui/gui.hpp>

namespace GUI::TIP {

constexpr STRING::Hot NAME = "tip";

constexpr Whole REST = 30;

constexpr STRING::Hot PLATE = "tip";

constexpr STRING::Hot LABEL = "tip.label";

constexpr STRING::Hot HINT = ".hint";

constexpr Whole LINES = 2;

void note(Handle document, STRING::Hot id, const String &line);

void follow(Handle document, Flag on);

void beside(Handle document, Side side);

namespace GET {

auto note(Handle document, STRING::Hot id) -> String;

auto notes(Handle document, const String &prefix) -> Vector<String>;

}  // namespace GET

#if SR_SAC == SR_NONE
inline void note(Handle, STRING::Hot, const String &) {}
inline void follow(Handle, Flag) {}
inline void beside(Handle, Side) {}
inline auto GET::note(Handle, STRING::Hot) -> String { return {}; }
inline auto GET::notes(Handle, const String &) -> Vector<String> { return {}; }
#endif

}  // namespace GUI::TIP
