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
#include <common.hpp>
#include <logger/logger.hpp>
#include <filesystem>

namespace {
constexpr STRING::Hot DIRECTORY = "logs";
constexpr STRING::Hot ENDING = ".log";
constexpr STRING::Hot PREVIOUS = ".previous.log";
constexpr Whole SECOND = 2;

String named = "islands";

auto directory() -> std::filesystem::path {
  return std::filesystem::path(COMMON::STATE) / DIRECTORY;
}

auto cleared(const String &stem) -> Flag {
  std::error_code slip;
  const String own = LOGGER::file(stem);
  std::filesystem::rename(own, directory() / (stem + PREVIOUS), slip);
  return !slip || !std::filesystem::exists(own, slip);
}

auto opened() -> String {
  std::error_code slip;
  std::filesystem::create_directories(directory(), slip);
  String stem = named;
  for (Whole at = SECOND; !cleared(stem); at += 1)
    stem = named + "." + std::to_string(at);
  return LOGGER::file(stem);
}
}  // namespace

auto LOGGER::file(const String &name) -> String {
  return (directory() / (name + ENDING)).string();
}

void LOGGER::SET::name(const String &name) { named = name; }

auto LOGGER::GET::path() -> const String & {
  static const String file = opened();
  return file;
}
