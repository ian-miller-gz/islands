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
#include <island/gui/gui.internal.hpp>
#include <island/input.hpp>
#include <utility>

namespace GUI::FIELD {

auto letters(const String &run, Whole at) -> Whole;

auto offset(const String &run, Whole count) -> Whole;

auto beside(const String &run, Whole at, Flag ahead) -> Whole;

auto word(const String &run, Whole at) -> std::pair<Whole, Whole>;

auto step(const String &run, Whole at, Flag ahead) -> Whole;

auto span(const Properties &properties) -> std::pair<Whole, Whole>;

auto insert(Handle document, Whole index, Whole codepoint) -> Flag;

auto cut(Handle document, Whole index, Flag ahead) -> Flag;

void move(Handle document, Whole index, Whole landed, Flag shift);

auto paste(Handle document, Whole index) -> Flag;

void copy(Handle document, Whole index);

auto fold(Handle document, Whole index, const INPUT::KEYS::Event &event)
  -> Flag;

}  // namespace GUI::FIELD
