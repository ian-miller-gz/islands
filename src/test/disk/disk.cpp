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
#include <common.hpp>

#include <filesystem>
#include <iostream>

namespace {
using namespace IO::DISK;

const String ROOT = "disk.box/\xC3\xA4 folder \xE2\x98\x82";
const String PICTURE = ROOT + "/a.picture", LOG = ROOT + "/b.log",
             MOVED = ROOT + "/c.log";
constexpr Whole MOST = 1'000'000, YEAR = 31'536'000;

const Vector<Byte> SMALL = {1, 13, 10, 26, 0, Byte(255), 7};
const Vector<Byte> LARGER(200'000, 7);

auto check(STRING::Hot name, Flag ok) -> Status {
  std::cout << (ok ? "PASS " : "FAIL ") << name << std::endl;
  return ok ? 0 : 1;
}

auto holds(const String &path, const Vector<Byte> &wanted) -> Flag {
  Vector<Byte> bytes;
  return read(path, bytes, MOST) == DONE && bytes == wanted;
}

auto folders() -> Flag {
  return ready(ROOT) == DONE && ready(ROOT) == DONE && writable(ROOT) &&
         writable(ROOT + "/not/yet") && ready("") == ABSENT;
}

auto replaces() -> Flag {
  Vector<Byte> bytes;
  return read(PICTURE, bytes, MOST) == ABSENT &&
         replace(PICTURE, SMALL, true) == DONE && holds(PICTURE, SMALL) &&
         replace(PICTURE, LARGER, true) == DONE && holds(PICTURE, LARGER) &&
         read(PICTURE, bytes, LARGER.size() - 1) == LARGE && bytes.empty() &&
         head(PICTURE, bytes, 3) == DONE && bytes.size() == 3;
}

auto stands() -> Flag {
  Stand file, folder;
  return stand(PICTURE, file) == DONE && file.size == LARGER.size() &&
         !file.folder && file.time > Integer(50 * YEAR) &&
         stand(ROOT, folder) == DONE && folder.folder &&
         stand(ROOT + "/none", file) == ABSENT;
}

auto refuses() -> Flag {
  Flag well = true;
  for (const Failure failure : {WRITE, SYNC, ROOM}) {
    fail(failure);
    well = well && replace(PICTURE, SMALL, true) != DONE;
  }
  fail(NOTHING);
  return well && holds(PICTURE, LARGER) && list(ROOT, ".new").empty() &&
         replace(ROOT, SMALL, true) != DONE;
}

auto pieces() -> Flag {
  Beside one = begin(PICTURE), other = begin(PICTURE);
  const Flag alone = one.answer == DONE && other.answer == HELD;
  const Flag well = add(one, SMALL) == DONE && add(one, SMALL) == DONE &&
                    done(one, false) == DONE;
  Beside left = begin(PICTURE);
  static_cast<void>(add(left, LARGER));
  drop(left);
  Stand file;
  return alone && well && stand(PICTURE, file) == DONE &&
         file.size == 2 * SMALL.size() && list(ROOT, ".new").empty();
}

auto appends(File &file) -> Flag {
  Vector<Byte> twice = SMALL;
  twice.insert(twice.end(), SMALL.begin(), SMALL.end());
  return open(LOG, file) == DONE && append(file, SMALL) == DONE &&
         append(file, LARGER) == DONE && cut(file, SMALL.size()) == DONE &&
         append(file, SMALL) == DONE && sync(file) == DONE && holds(LOG, twice);
}

auto holds(File &file) -> Flag {
  File other;
  const Flag barred = held(LOG) && open(LOG, other) == HELD;
  const Flag moved = rename(LOG, MOVED) == DONE && held(MOVED);
  close(file);
  return barred && moved && !held(MOVED) && !held(LOG);
}

auto shares() -> Flag {
  File reader;
  const Flag well =
    open(PICTURE, reader) == DONE && replace(PICTURE, LARGER, true) == DONE;
  close(reader);
  return well && holds(PICTURE, LARGER);
}

auto lists() -> Flag {
  return list(ROOT, "") == Vector<String>{"a.picture", "c.log"} &&
         list(ROOT, ".log") == Vector<String>{"c.log"} &&
         list(ROOT + "/none", "").empty() && remove(MOVED) == DONE &&
         remove(MOVED) == ABSENT;
}

auto places() -> Flag {
  using namespace COMMON::PLATFORM;
  Flag well = std::filesystem::path(home()).is_absolute() &&
              std::filesystem::path(cache()).is_absolute();
  for (const Place kind : {DOCUMENTS, MUSIC, PICTURES})
    well = well && std::filesystem::path(place(kind)).is_absolute();
  const std::filesystem::path here = std::filesystem::current_path();
  for (const String &drive : drives())
    if (here.root_name() == drive) return well;
  return well && drives().empty();
}
}  // namespace

int main() {
  std::filesystem::remove_all("disk.box");
  Status status = check("folders", folders());
  File file;
  status |= check("replaces", replaces());
  status |= check("stands", stands());
  status |= check("refuses", refuses());
  status |= check("pieces", pieces());
  status |= check("appends", appends(file));
  status |= check("holds", holds(file));
  status |= check("shares", shares());
  status |= check("lists", lists());
  status |= check("places", places());
  std::filesystem::remove_all("disk.box");
  return status;
}
