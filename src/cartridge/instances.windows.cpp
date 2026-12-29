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

#include <filesystem>
#include <string>

#define NOMINMAX
#define NOUSER
#include <windows.h>

namespace {
constexpr const wchar_t *EVENT = L"Local\\Islands.Close.";
constexpr STRING::Hot LEAF = "islands";
constexpr DWORD ASKED = 0;
constexpr Whole HIGH = 32;
HANDLE requested = nullptr;

auto named(Whole process) -> std::wstring {
  return EVENT + std::to_wstring(process);
}
}  // namespace

auto INSTANCES::PROCESS::home() -> std::filesystem::path {
  std::error_code slip;
  return std::filesystem::temp_directory_path(slip) / LEAF;
}

auto INSTANCES::PROCESS::begun(Whole process) -> String {
  const HANDLE opened = OpenProcess(
    PROCESS_QUERY_LIMITED_INFORMATION, FALSE, static_cast<DWORD>(process));
  if (opened == nullptr) return {};
  FILETIME created = {}, exited = {}, kernel = {}, user = {};
  DWORD code = 0;
  const Flag told =
    GetProcessTimes(opened, &created, &exited, &kernel, &user) != 0 &&
    GetExitCodeProcess(opened, &code) != 0 && code == STILL_ACTIVE;
  CloseHandle(opened);
  if (!told) return {};
  return std::to_string(
    static_cast<unsigned long long>(created.dwHighDateTime) << HIGH |
    created.dwLowDateTime);
}

void INSTANCES::PROCESS::open() {
  if (requested == nullptr)
    requested = CreateEventW(
      nullptr, TRUE, FALSE, named(COMMON::PLATFORM::identity()).c_str());
}

auto INSTANCES::PROCESS::request(Whole process) -> Flag {
  const HANDLE event =
    OpenEventW(EVENT_MODIFY_STATE, FALSE, named(process).c_str());
  if (event == nullptr) return false;
  const Flag sent = SetEvent(event) != 0;
  CloseHandle(event);
  return sent;
}

auto INSTANCES::asked() -> Flag {
  return requested != nullptr &&
         WaitForSingleObject(requested, ASKED) == WAIT_OBJECT_0;
}
