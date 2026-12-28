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
#include <shell/engine/engine.hpp>
#include <island/input.hpp>

namespace ISLAND::SHELL {

void version(::SHELL::Session &session);

void status(::SHELL::Session &session);

auto commands() -> const Vector<::SHELL::Command> &;

void resize(::SHELL::Session &session);

auto debug() -> const Vector<::SHELL::Command> *;
void dialog(::SHELL::Session &session);
void hover(::SHELL::Session &session);

void hand(::SHELL::Session &session);

void chord(::SHELL::Session &session);

void notch(::SHELL::Session &session);

void files(::SHELL::Session &session);

auto settings() -> const Vector<::SHELL::ENGINE::Setting> &;

namespace LOGS {
auto level() -> String;
auto set(const String &value) -> Flag;
}  // namespace LOGS

namespace DRIVE {
auto composed(const String &name, INPUT::KEYS::Event &event) -> Flag;

void settle(INPUT::KEYS::Event &event);

auto held(const String &said, const INPUT::KEYS::Event &event, Flag &lifted)
  -> Flag;
}  // namespace DRIVE

}  // namespace ISLAND::SHELL
