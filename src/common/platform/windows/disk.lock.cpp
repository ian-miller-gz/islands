#pragma region COPYRIGHT
/* ===========================================================================
 *              (C) Copyright 2025 - Islands-Engine - Ian Miller             *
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
#include <common/platform/disk.windows.hpp>
namespace {
using namespace IO::DISK;

constexpr DWORD BEYOND = 0x40000000;

auto told(BOOL done) -> Answer {
  return done ? DONE : SYSTEM::answered(UNWRITABLE);
}

}  // namespace

auto IO::DISK::SYSTEM::lock(Handle handle, Flag shared) -> Answer {
  OVERLAPPED place = {};
  place.OffsetHigh = ::BEYOND;
  const DWORD kind = shared ? 0 : LOCKFILE_EXCLUSIVE_LOCK;
  return ::told(
    ::LockFileEx(
      WINDOWS::native(handle), kind | LOCKFILE_FAIL_IMMEDIATELY, 0, 1, 0,
      &place));
}

auto IO::DISK::SYSTEM::cut(Handle handle, Whole size) -> Answer {
  if (failing() == WRITE) return UNWRITABLE;
  FILE_END_OF_FILE_INFO end = {};
  end.EndOfFile.QuadPart = LONGLONG(size);
  return ::told(
    ::SetFileInformationByHandle(
      WINDOWS::native(handle), FileEndOfFileInfo, &end, sizeof(end)));
}

auto IO::DISK::SYSTEM::sync(Handle handle) -> Answer {
  if (failing() == SYNC) return BROKEN;
  return ::told(::FlushFileBuffers(WINDOWS::native(handle)));
}

void IO::DISK::SYSTEM::settle(const String &) {}

auto IO::DISK::SYSTEM::spelled(const String &path) -> String {
  std::error_code refusal;
  const auto own = std::filesystem::weakly_canonical(path, refusal);
  return refusal ? path : own.string();
}

auto IO::DISK::SYSTEM::allowed(const String &folder) -> Flag {
  const HANDLE entered = WINDOWS::entered(folder, FILE_ADD_FILE);
  if (entered == INVALID_HANDLE_VALUE) return false;
  ::CloseHandle(entered);
  return true;
}
