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
#pragma once

#include <common/types.hpp>

namespace IO::DISK {
enum Answer { DONE, ABSENT, UNREADABLE, UNWRITABLE, FULL, LARGE, HELD, BROKEN };

struct Stand {
  Whole size = 0;
  std::int64_t time = 0;
  Flag folder = false;
};

auto read(const String &path, Vector<Byte> &bytes, Whole most) -> Answer;

auto head(const String &path, Vector<Byte> &bytes, Whole count) -> Answer;

auto stand(const String &path, Stand &stand) -> Answer;

auto followed(const String &path) -> String;

auto writable(const String &folder) -> Flag;

auto ready(const String &folder) -> Answer;

auto list(const String &folder, const String &ending) -> Vector<String>;

auto rename(const String &from, const String &to) -> Answer;

auto remove(const String &path) -> Answer;

using Handle = int;
constexpr Handle SHUT = -1;

auto replace(const String &path, const Vector<Byte> &bytes, Flag synced)
  -> Answer;

struct Beside {
  String path;
  Handle handle = SHUT;
  Answer answer = DONE;
};

auto begin(const String &path) -> Beside;

auto add(Beside &beside, const Vector<Byte> &bytes) -> Answer;

auto done(Beside &beside, Flag synced) -> Answer;

void drop(Beside &beside);

struct File {
  Handle handle = SHUT;
};

auto open(const String &path, File &file) -> Answer;

auto held(const String &path) -> Flag;

auto append(File &file, const Vector<Byte> &bytes) -> Answer;

auto sync(File &file) -> Answer;

auto cut(File &file, Whole size) -> Answer;

void close(File &file);

enum Failure { NOTHING, WRITE, SYNC, ROOM };

void fail(Failure failure);
}  // namespace IO::DISK
