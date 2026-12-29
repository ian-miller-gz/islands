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

#include <common.hpp>

namespace INSTANCES {
struct Instance {
  Whole process = 0;
  String begun;
  String name;
  String bundle;
  String home;
  String log;
};

void enter(const String &name, const String &bundle);

void leave();

auto list() -> Vector<Instance>;

auto standing(Whole process) -> Flag;

auto alive(Whole process) -> Flag;

auto fell(Whole process) -> Flag;

auto ask(Whole process) -> Flag;

auto asked() -> Flag;

auto log(const String &bundle) -> String;
}  // namespace INSTANCES
