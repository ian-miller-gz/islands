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
#include <common/platform/paths.hpp>
#include <logger.hpp>

#include <algorithm>
#include <csignal>
#include <filesystem>
#include <iostream>

namespace {

constexpr STRING::Hot NAME = "Fixture";
constexpr STRING::Hot BUNDLE = "cartridges/.test/fixture";
constexpr STRING::Hot SECOND = "fixture.2";
constexpr STRING::Hot FORGED = "0";

volatile std::sig_atomic_t noted = 0;

void note(int) { noted = 1; }

auto check(STRING::Hot name, Flag ok) -> Status {
  std::cout << (ok ? "PASS " : "FAIL ") << name << std::endl;
  return ok ? 0 : 1;
}

auto found(Whole process) -> INSTANCES::Instance {
  for (const auto &one : INSTANCES::list())
    if (one.process == process) return one;
  return {};
}

auto forged(Whole self) -> Status {
  INSTANCES::Instance other = found(self);
  other.begun = FORGED;
  INSTANCES::RECORD::write(INSTANCES::RECORD::file(self), other);
  Status status = check(
    "a record of an earlier process does not stand",
    !INSTANCES::standing(self));
  status |= check("its run fell", INSTANCES::fell(self));
  status |= check("and the list sweeps it", found(self).process == 0);
  return status | check(
                    "off the disk too",
                    !std::filesystem::exists(INSTANCES::RECORD::file(self)));
}

}  // namespace

auto listed() -> Status {
  const Whole self = COMMON::PLATFORM::identity();
  std::signal(SIGTERM, note);
  LOGGER::SET::name(INSTANCES::log(BUNDLE));
  INSTANCES::enter(NAME, BUNDLE);
  const INSTANCES::Instance own = found(self);
  Status status = check("a run that states itself is found", own.name == NAME);
  status |= check("with its bundle", own.bundle == BUNDLE);
  status |= check("its home", own.home == COMMON::HOME);
  status |= check("and its log", own.log == LOGGER::GET::path());
  status |= check(
    "a second run logs beside the first", INSTANCES::log(BUNDLE) == SECOND);
  status |= check("it stands", INSTANCES::standing(self));
  status |= check("and has not fallen", !INSTANCES::fell(self));
  status |= check("a request reaches it", INSTANCES::ask(self));
  status |= check("and is read", INSTANCES::asked() || noted != 0);
  status |= forged(self);
  INSTANCES::enter(NAME, BUNDLE);
  INSTANCES::leave();
  status |= check("a run that left is gone", !INSTANCES::standing(self));
  status |= check("and did not fall", !INSTANCES::fell(self));
  status |= check("though its process runs", INSTANCES::alive(self));
  status |= check("no process has number 0", !INSTANCES::alive(0));
  return status |
         check("nothing is asked of a run that left", !INSTANCES::ask(self));
}
