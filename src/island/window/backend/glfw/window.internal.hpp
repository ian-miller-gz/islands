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
#include <GLFW/glfw3.h>
#include <common.hpp>
#include <island/input.hpp>

namespace WINDOW::BACKEND::GLFW {
extern GLFWwindow *window;
void wire(GLFWwindow *held);
void track(GLFWwindow *held);
void receive(GLFWwindow *held);

void settle();

auto chord() -> INPUT::Chord;

void follow();

auto carried() -> Flag;

void stir();

void keep();
void forget();

using Key = int;

auto chordable(Key key) -> Flag;

void watch();

auto number(GLFWwindow *held) -> Whole;

void stand(GLFWwindow *held);

auto reporting() -> GLFWwindow *;

void dress(GLFWcursor *cursor);
}  // namespace WINDOW::BACKEND::GLFW
