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
#include <algorithm>
#include <filesystem>
#include <utility>

#include <cartridge/instances.internal.hpp>
#include <common/constants.hpp>
#include <common/platform/paths.hpp>
#include <logger.hpp>
#define LOGGER_CATEGORY "~/cartridge::instances"

namespace fs = std::filesystem;

namespace INSTANCES {
namespace {
constexpr STRING::Hot LEAF = "running";
constexpr STRING::Hot PART = ".part";

auto directory() -> fs::path { return PROCESS::home() / LEAF; }

auto laid() -> Flag {
  const fs::path home = PROCESS::home();
  std::error_code slip;
  fs::create_directories(directory(), slip);
  if (slip || fs::is_symlink(home, slip)) return false;
  fs::permissions(home, fs::perms::owner_all, slip);
  return !slip;
}

auto stands(const Instance &instance) -> Flag {
  return instance.process != 0 && !instance.begun.empty() &&
         PROCESS::begun(instance.process) == instance.begun;
}
}  // namespace
}  // namespace INSTANCES

auto INSTANCES::RECORD::file(Whole process) -> fs::path {
  return directory() / std::to_string(process);
}

void INSTANCES::enter(const String &name, const String &bundle) {
  const Whole self = COMMON::PLATFORM::identity();
  const String began = PROCESS::begun(self);
  if (began.empty()) return;
  PROCESS::open();
  const fs::path into = RECORD::file(self);
  const fs::path part = into.string() + PART;
  std::error_code slip;
  const Flag open = laid();
  if (open) {
    RECORD::write(
      part, {self, began, name, bundle, COMMON::HOME, LOGGER::GET::path()});
    fs::rename(part, into, slip);
  }
  if (!open || slip)
    LOGGER::get(LOGGER_CATEGORY)
      .warn("No other engine will find this one: %s", into.string().c_str());
  list();
}

void INSTANCES::leave() {
  std::error_code slip;
  fs::remove(RECORD::file(COMMON::PLATFORM::identity()), slip);
}

auto INSTANCES::list() -> Vector<Instance> {
  Vector<Instance> running;
  std::error_code slip;
  for (const auto &entry : fs::directory_iterator(directory(), slip)) {
    if (entry.path().extension() == PART) continue;
    const Instance found = RECORD::read(entry.path());
    std::error_code gone;
    if (stands(found))
      running.push_back(found);
    else
      fs::remove(entry.path(), gone);
  }
  std::ranges::sort(running, {}, [](const Instance &one) {
    return std::pair(one.begun.size(), one.begun);
  });
  return running;
}

auto INSTANCES::standing(Whole process) -> Flag {
  return stands(RECORD::read(RECORD::file(process)));
}

auto INSTANCES::alive(Whole process) -> Flag {
  return process != 0 && !PROCESS::begun(process).empty();
}

auto INSTANCES::fell(Whole process) -> Flag {
  const Instance found = RECORD::read(RECORD::file(process));
  return found.process != 0 && !stands(found);
}

auto INSTANCES::ask(Whole process) -> Flag {
  return standing(process) && PROCESS::request(process);
}
