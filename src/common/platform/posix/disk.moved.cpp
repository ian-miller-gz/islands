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

#include <algorithm>
#include <cerrno>

#include <unistd.h>

namespace {
using namespace IO::DISK;

constexpr Whole PIECE = Whole{1} << 16;
constexpr Whole HALF = 2;

auto interrupted(ssize_t moved) -> Flag { return moved < 0 && errno == EINTR; }

auto written(Handle handle, const Byte *bytes, Whole count) -> Answer {
  while (count > 0) {
    const ssize_t moved = ::write(handle, bytes, count);
    if (::interrupted(moved)) continue;
    if (moved < 0) return SYSTEM::answered(UNWRITABLE);
    bytes += moved;
    count -= Whole(moved);
  }
  return DONE;
}

}  // namespace

auto IO::DISK::SYSTEM::read(Handle handle, Vector<Byte> &bytes, Whole most)
  -> Answer {
  const Whole last = bytes.size() + most;
  while (bytes.size() < last) {
    const Whole from = bytes.size(), piece = std::min(::PIECE, last - from);
    bytes.resize(from + piece);
    const ssize_t moved = ::read(handle, bytes.data() + from, piece);
    bytes.resize(from + Whole(std::max<ssize_t>(moved, 0)));
    if (::interrupted(moved)) continue;
    if (moved < 0) return answered(UNREADABLE);
    if (moved == 0) return DONE;
  }
  return DONE;
}

auto IO::DISK::SYSTEM::write(Handle handle, const Byte *bytes, Whole count)
  -> Answer {
  if (failing() == WRITE) return UNWRITABLE;
  if (failing() != ROOM) return ::written(handle, bytes, count);
  const Answer half = ::written(handle, bytes, count / ::HALF);
  return half == DONE ? FULL : half;
}
