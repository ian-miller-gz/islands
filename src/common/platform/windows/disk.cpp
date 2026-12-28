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

#include <fcntl.h>
#include <io.h>

namespace {
using namespace IO::DISK;
using Facts = BY_HANDLE_FILE_INFORMATION;

constexpr DWORD CHANGING = GENERIC_READ | GENERIC_WRITE | DELETE;
constexpr Whole TICKS = 10'000'000;
constexpr Whole EPOCH = 11'644'473'600;
constexpr int WAYS[] = {_O_RDONLY, _O_RDWR, _O_RDWR | _O_APPEND};

auto whole(DWORD high, DWORD low) -> Whole { return Whole{high} << 32 | low; }

auto shown(const Facts &facts) -> Stand {
  const FILETIME &time = facts.ftLastWriteTime;
  const Whole since = ::whole(time.dwHighDateTime, time.dwLowDateTime);
  return {
    ::whole(facts.nFileSizeHigh, facts.nFileSizeLow),
    std::int64_t(since / ::TICKS) - std::int64_t(::EPOCH),
    (facts.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0};
}

auto told(const String &path, Facts &facts) -> Flag {
  const HANDLE file = WINDOWS::entered(path, FILE_READ_ATTRIBUTES);
  if (file == INVALID_HANDLE_VALUE) return false;
  const Flag told = ::GetFileInformationByHandle(file, &facts) != 0;
  ::CloseHandle(file);
  return told;
}

}  // namespace

auto IO::DISK::SYSTEM::open(const String &path, Way way, Handle &handle)
  -> Answer {
  const Flag reading = way == READING;
  handle = SHUT;
  const HANDLE file = ::CreateFileW(
    WINDOWS::wide(path).c_str(), reading ? GENERIC_READ : ::CHANGING,
    WINDOWS::SHARED, nullptr, reading ? OPEN_EXISTING : OPEN_ALWAYS,
    FILE_ATTRIBUTE_NORMAL, nullptr);
  if (file == INVALID_HANDLE_VALUE)
    return SYSTEM::answered(reading ? UNREADABLE : UNWRITABLE);
  handle = ::_open_osfhandle(
    reinterpret_cast<intptr_t>(file), ::WAYS[way] | _O_BINARY | _O_NOINHERIT);
  if (handle == SHUT) ::CloseHandle(file);
  return handle == SHUT ? BROKEN : DONE;
}

auto IO::DISK::SYSTEM::stand(Handle handle, Stand &stand) -> Answer {
  Facts facts = {};
  if (!::GetFileInformationByHandle(WINDOWS::native(handle), &facts))
    return SYSTEM::answered(UNREADABLE);
  stand = ::shown(facts);
  return DONE;
}

auto IO::DISK::stand(const String &path, Stand &stand) -> Answer {
  Facts facts = {};
  if (!::told(path, facts)) return SYSTEM::answered(UNREADABLE);
  stand = ::shown(facts);
  return DONE;
}

auto IO::DISK::SYSTEM::same(Handle handle, const String &path) -> Flag {
  Facts ours = {}, theirs = {};
  if (!::GetFileInformationByHandle(WINDOWS::native(handle), &ours))
    return false;
  if (!::told(path, theirs)) return false;
  return ours.dwVolumeSerialNumber == theirs.dwVolumeSerialNumber &&
         ours.nFileIndexHigh == theirs.nFileIndexHigh &&
         ours.nFileIndexLow == theirs.nFileIndexLow;
}

void IO::DISK::SYSTEM::permit(Handle, const String &) {}

void IO::DISK::SYSTEM::close(Handle &handle) {
  if (handle != SHUT) ::_close(handle);
  handle = SHUT;
}
