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
#include <common/platform/disk.hpp>

#include <cstdio>
#include <filesystem>

#include <sys/file.h>
#include <unistd.h>

namespace {
using namespace IO::DISK;

auto told(int result) -> Answer {
  return result == 0 ? DONE : SYSTEM::answered(UNWRITABLE);
}

}  // namespace

auto IO::DISK::SYSTEM::lock(Handle handle, Flag shared) -> Answer {
  return ::told(::flock(handle, (shared ? LOCK_SH : LOCK_EX) | LOCK_NB));
}

auto IO::DISK::SYSTEM::cut(Handle handle, Whole size) -> Answer {
  if (failing() == WRITE) return UNWRITABLE;
  return ::told(::ftruncate(handle, off_t(size)));
}

auto IO::DISK::SYSTEM::sync(Handle handle) -> Answer {
  if (failing() == SYNC) return BROKEN;
  return ::told(::fsync(handle));
}

void IO::DISK::SYSTEM::settle(const String &path) {
  const String folder = std::filesystem::path(path).parent_path().string();
  Handle handle = SHUT;
  if (open(folder.empty() ? "." : folder, READING, handle) == DONE)
    static_cast<void>(::fsync(handle));
  close(handle);
}

auto IO::DISK::SYSTEM::rename(const String &from, const String &to) -> Answer {
  return ::told(std::rename(from.c_str(), to.c_str()));
}

auto IO::DISK::SYSTEM::spelled(const String &path) -> String { return path; }

auto IO::DISK::SYSTEM::allowed(const String &folder) -> Flag {
  return ::access(folder.c_str(), W_OK | X_OK) == 0;
}
