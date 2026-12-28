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
#include <common/platform/disk.hpp>

#include <cerrno>

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

namespace {
using namespace IO::DISK;

constexpr int REFUSED = -1;
constexpr mode_t PERMITTED = 0666;
constexpr mode_t PERMISSIONS = 07777;
constexpr int WAYS[] = {
  O_RDONLY | O_NONBLOCK | O_CLOEXEC, O_RDWR | O_CREAT | O_CLOEXEC,
  O_RDWR | O_CREAT | O_APPEND | O_CLOEXEC};

struct Meaning {
  int error;
  Answer answer;
};
constexpr Meaning MEANINGS[] = {
  {ENOENT, ABSENT}, {ENOTDIR, ABSENT},   {ENOSPC, FULL},     {EDQUOT, FULL},
  {EFBIG, FULL},    {EWOULDBLOCK, HELD}, {EROFS, UNWRITABLE}};
constexpr int DENIED[] = {EACCES, EPERM, EISDIR};

auto shown(const struct stat &found) -> Stand {
  return {
    Whole(found.st_size), std::int64_t(found.st_mtime), S_ISDIR(found.st_mode)};
}

}  // namespace

auto IO::DISK::SYSTEM::answered(Answer refused) -> Answer {
  const int error = errno;
  for (const int denied : ::DENIED)
    if (denied == error) return refused;
  for (const ::Meaning &meaning : ::MEANINGS)
    if (meaning.error == error) return meaning.answer;
  return BROKEN;
}

auto IO::DISK::SYSTEM::open(const String &path, Way way, Handle &handle)
  -> Answer {
  handle = ::open(path.c_str(), ::WAYS[way], ::PERMITTED);
  if (handle != ::REFUSED) return DONE;
  handle = SHUT;
  return answered(way == READING ? UNREADABLE : UNWRITABLE);
}

auto IO::DISK::SYSTEM::stand(Handle handle, Stand &stand) -> Answer {
  struct stat found = {};
  if (::fstat(handle, &found) == ::REFUSED) return answered(UNREADABLE);
  stand = ::shown(found);
  return DONE;
}

auto IO::DISK::stand(const String &path, Stand &stand) -> Answer {
  struct stat found = {};
  if (::stat(path.c_str(), &found) == ::REFUSED)
    return SYSTEM::answered(UNREADABLE);
  stand = ::shown(found);
  return DONE;
}

auto IO::DISK::SYSTEM::same(Handle handle, const String &path) -> Flag {
  struct stat ours = {}, theirs = {};
  if (::fstat(handle, &ours) == ::REFUSED) return false;
  if (::stat(path.c_str(), &theirs) == ::REFUSED) return false;
  return ours.st_ino == theirs.st_ino && ours.st_dev == theirs.st_dev;
}

void IO::DISK::SYSTEM::permit(Handle handle, const String &path) {
  struct stat found = {};
  if (::stat(path.c_str(), &found) == ::REFUSED) return;
  static_cast<void>(::fchmod(handle, found.st_mode & ::PERMISSIONS));
}

void IO::DISK::SYSTEM::close(Handle &handle) {
  if (handle != SHUT) ::close(handle);
  handle = SHUT;
}
