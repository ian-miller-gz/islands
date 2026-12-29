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
#include <cartridge/instances.internal.hpp>
#include <common/disk.hpp>
#include <sstream>

namespace fs = std::filesystem;

namespace {
constexpr Whole MOST = 65536;
}  // namespace

auto INSTANCES::RECORD::read(const fs::path &from) -> Instance {
  Instance found;
  Vector<Byte> bytes;
  if (IO::DISK::read(from.string(), bytes, MOST) != IO::DISK::DONE)
    return found;
  std::istringstream record(String(bytes.begin(), bytes.end()));
  String line, key, value;
  while (std::getline(record, line)) {
    if (!STRING::pair(line, key, value)) continue;
    if (key == "process") found.process = STRING::number<Whole>(value);
    if (key == "begun") found.begun = value;
    if (key == "name") found.name = value;
    if (key == "bundle") found.bundle = value;
    if (key == "home") found.home = value;
    if (key == "log") found.log = value;
  }
  return found;
}

void INSTANCES::RECORD::write(const fs::path &into, const Instance &own) {
  IO::STREAMS::Output record(into);
  record << "process: " << own.process << "\nbegun: " << own.begun
         << "\nname: " << own.name << "\nbundle: " << own.bundle
         << "\nhome: " << own.home << "\nlog: " << own.log << "\n";
}
