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
#include <common/platform/disk.windows.hpp>

#include <filesystem>

#include <io.h>

namespace {
using namespace IO::DISK;

struct Meaning {
  DWORD error;
  Answer answer;
};
constexpr Meaning MEANINGS[] = {
  {ERROR_FILE_NOT_FOUND, ABSENT},    {ERROR_PATH_NOT_FOUND, ABSENT},
  {ERROR_INVALID_NAME, ABSENT},      {ERROR_DIRECTORY, ABSENT},
  {ERROR_INVALID_DRIVE, ABSENT},     {ERROR_BAD_PATHNAME, ABSENT},
  {ERROR_DISK_FULL, FULL},           {ERROR_HANDLE_DISK_FULL, FULL},
  {ERROR_DISK_QUOTA_EXCEEDED, FULL}, {ERROR_FILE_TOO_LARGE, FULL},
  {ERROR_LOCK_VIOLATION, HELD},      {ERROR_SHARING_VIOLATION, HELD},
  {ERROR_WRITE_PROTECT, UNWRITABLE}};
constexpr DWORD DENIED[] = {
  ERROR_ACCESS_DENIED, ERROR_PRIVILEGE_NOT_HELD, ERROR_DELETE_PENDING};

}  // namespace

auto IO::DISK::WINDOWS::wide(const String &path) -> std::wstring {
  return std::filesystem::path(path).wstring();
}

auto IO::DISK::WINDOWS::native(Handle handle) -> HANDLE {
  return reinterpret_cast<HANDLE>(::_get_osfhandle(handle));
}

auto IO::DISK::SYSTEM::answered(Answer refused) -> Answer {
  const DWORD error = ::GetLastError();
  for (const DWORD denied : ::DENIED)
    if (denied == error) return refused;
  for (const ::Meaning &meaning : ::MEANINGS)
    if (meaning.error == error) return meaning.answer;
  return BROKEN;
}

auto IO::DISK::WINDOWS::entered(const String &path, DWORD access) -> HANDLE {
  return ::CreateFileW(
    wide(path).c_str(), access, SHARED, nullptr, OPEN_EXISTING,
    FILE_FLAG_BACKUP_SEMANTICS, nullptr);
}
