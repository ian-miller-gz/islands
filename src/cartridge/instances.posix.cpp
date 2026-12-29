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
#include <unistd.h>

#include <csignal>
#include <cstdlib>
#include <filesystem>
#include <iterator>
#include <sstream>

#include <cartridge/instances.internal.hpp>

namespace {
constexpr STRING::Hot PROCESSES = "/proc/";
constexpr STRING::Hot STATED = "/stat";
constexpr Char NAMED = ')';
constexpr Whole BEGAN = 20;
constexpr STRING::Hot RUNTIME = "XDG_RUNTIME_DIR";
constexpr STRING::Hot LEAF = "islands";
constexpr STRING::Hot ENDED[] = {"Z", "X"};
}  // namespace

auto INSTANCES::PROCESS::home() -> std::filesystem::path {
  std::error_code slip;
  const char *base = std::getenv(RUNTIME);
  if (base && *base && std::filesystem::is_directory(base, slip))
    return std::filesystem::path(base) / LEAF;
  return std::filesystem::temp_directory_path(slip) /
         (String(LEAF) + "-" + std::to_string(::geteuid()));
}

auto INSTANCES::PROCESS::begun(Whole process) -> String {
  if (::kill(static_cast<pid_t>(process), 0) != 0) return {};
  IO::STREAMS::Input file(PROCESSES + std::to_string(process) + STATED);
  const String line{std::istreambuf_iterator<Char>(file), {}};
  const auto named = line.rfind(NAMED);
  if (named == String::npos) return {};
  std::istringstream words(line.substr(named + 1));
  String word;
  for (Whole at = 0; at < BEGAN; at += 1)
    if (!(words >> word) || word == ENDED[0] || word == ENDED[1]) return {};
  return word;
}

void INSTANCES::PROCESS::open() {}

auto INSTANCES::PROCESS::request(Whole process) -> Flag {
  return ::kill(static_cast<pid_t>(process), SIGTERM) == 0;
}

auto INSTANCES::asked() -> Flag { return false; }
