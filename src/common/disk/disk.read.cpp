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

#include <limits>

namespace {
using namespace IO::DISK;

constexpr Whole ALL = std::numeric_limits<Whole>::max();

auto opened(const String &path, Handle &handle, Stand &found) -> Answer {
  if (const Answer refused = SYSTEM::open(path, SYSTEM::READING, handle))
    return refused;
  const Answer answer = SYSTEM::stand(handle, found);
  if (answer != DONE || !found.folder) return answer;
  return UNREADABLE;
}

}  // namespace

auto IO::DISK::read(const String &path, Vector<Byte> &bytes, Whole most)
  -> Answer {
  bytes.clear();
  Handle handle = SHUT;
  Stand found;
  Answer answer = ::opened(path, handle, found);
  if (answer == DONE && found.size > most) answer = LARGE;
  if (answer == DONE) {
    bytes.reserve(found.size);
    answer = SYSTEM::read(handle, bytes, most == ::ALL ? most : most + 1);
  }
  SYSTEM::close(handle);
  if (answer == DONE && bytes.size() > most) answer = LARGE;
  if (answer != DONE) bytes = {};
  return answer;
}

auto IO::DISK::head(const String &path, Vector<Byte> &bytes, Whole count)
  -> Answer {
  bytes.clear();
  Handle handle = SHUT;
  Stand found;
  Answer answer = ::opened(path, handle, found);
  if (answer == DONE) answer = SYSTEM::read(handle, bytes, count);
  SYSTEM::close(handle);
  return answer;
}
