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
#include <GLFW/glfw3.h>
#include <common.hpp>
#include <island/input.hpp>
#include <optional>

namespace WINDOW::BACKEND::GLFW {
extern GLFWwindow *window;
void wire(GLFWwindow *held);
void track(GLFWwindow *held);
void receive(GLFWwindow *held);

void settle();

auto chord() -> INPUT::Chord;

void follow();

auto carried() -> Flag;

auto entered() -> GLFWmonitor *;

auto cut(const int *areas, int count) -> int;

void whole();

auto screen() -> GLFWmonitor *;

void stir();

void keep();
void forget();

auto coded(int key) -> Whole;

auto read(GLFWwindow *held, int mods) -> INPUT::Chord;

auto meant(GLFWwindow *held, const INPUT::Chord &said) -> INPUT::Chord;

void change(GLFWwindow *held, int key, INPUT::Chord chord);

void focus(GLFWwindow *held, Flag on);

void lose(GLFWwindow *held);

void refresh();

auto asked() -> std::optional<INPUT::Chord>;

void release();

auto dead() -> Flag;

namespace WAYLAND {
auto chord() -> std::optional<INPUT::Chord>;

void forget();
}  // namespace WAYLAND

void watch();

auto number(GLFWwindow *held) -> Whole;

void stand(GLFWwindow *held);

auto reporting() -> GLFWwindow *;

struct Ratio {
  double x = 1, y = 1;
};
auto ratio(GLFWwindow *held) -> Ratio;

void move(GLFWwindow *held, double x, double y);

void fit(GLFWwindow *held, int width, int height);

void dress(GLFWcursor *cursor);
}  // namespace WINDOW::BACKEND::GLFW
