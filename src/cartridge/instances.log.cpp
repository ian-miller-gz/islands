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
#include <filesystem>

#include <cartridge/cartridge.hpp>
#include <cartridge/instances.internal.hpp>
#include <common/disk.hpp>
#include <logger.hpp>

namespace fs = std::filesystem;

namespace INSTANCES {
namespace {
constexpr STRING::Hot BARE = "islands";
constexpr STRING::Hot LOCK = ".lock";
constexpr Whole SECOND = 2;

auto leaf(const String &bundle) -> String {
  if (bundle.empty() || bundle == CARTRIDGE::NONE) return BARE;
  const fs::path named = fs::path(bundle).lexically_normal();
  const fs::path last =
    named.has_filename() ? named.filename() : named.parent_path().filename();
  return last.empty() ? String(BARE) : last.string();
}

auto taken(const String &stem) -> Flag {
  static Vector<IO::DISK::File> claims;
  const fs::path log = LOGGER::file(stem);
  IO::DISK::ready(log.parent_path().string());
  IO::DISK::File claim;
  const auto answer =
    IO::DISK::open(fs::path(log).replace_extension(LOCK).string(), claim);
  if (answer == IO::DISK::DONE) claims.push_back(claim);
  return answer == IO::DISK::HELD;
}
}  // namespace
}  // namespace INSTANCES

auto INSTANCES::log(const String &bundle) -> String {
  const String own = leaf(bundle);
  String stem = own;
  for (Whole at = SECOND; taken(stem); at += 1)
    stem = own + "." + std::to_string(at);
  return stem;
}
