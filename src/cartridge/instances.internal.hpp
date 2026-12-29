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
#include <filesystem>

#include <cartridge/instances.hpp>

namespace INSTANCES::PROCESS {

auto home() -> std::filesystem::path;

auto begun(Whole process) -> String;

void open();

auto request(Whole process) -> Flag;

}  // namespace INSTANCES::PROCESS

namespace INSTANCES::RECORD {
auto file(Whole process) -> std::filesystem::path;
auto read(const std::filesystem::path &from) -> Instance;
void write(const std::filesystem::path &into, const Instance &own);
}  // namespace INSTANCES::RECORD
