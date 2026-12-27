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
auto IO::DISK::open(const String &path, File &file) -> Answer {
  close(file);
  Answer answer = SYSTEM::open(path, SYSTEM::APPENDING, file.handle);
  if (answer == DONE) answer = SYSTEM::lock(file.handle);
  Stand found;
  if (answer == DONE) answer = SYSTEM::stand(file.handle, found);
  if (answer == DONE && found.size == 0) SYSTEM::settle(path);
  if (answer != DONE) close(file);
  return answer;
}

auto IO::DISK::held(const String &path) -> Flag {
  Handle handle = SHUT;
  if (SYSTEM::open(path, SYSTEM::READING, handle) != DONE) return false;
  const Flag held = SYSTEM::lock(handle, true) == HELD;
  SYSTEM::close(handle);
  return held;
}

auto IO::DISK::append(File &file, const Vector<Byte> &bytes) -> Answer {
  if (file.handle == SHUT) return BROKEN;
  return SYSTEM::write(file.handle, bytes.data(), bytes.size());
}

auto IO::DISK::sync(File &file) -> Answer {
  return file.handle == SHUT ? BROKEN : SYSTEM::sync(file.handle);
}

auto IO::DISK::cut(File &file, Whole size) -> Answer {
  return file.handle == SHUT ? BROKEN : SYSTEM::cut(file.handle, size);
}

void IO::DISK::close(File &file) { SYSTEM::close(file.handle); }
