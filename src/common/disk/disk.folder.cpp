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

#include <algorithm>
#include <filesystem>
#include <system_error>

namespace {
using namespace IO::DISK;
using Path = std::filesystem::path;
using Folder = std::filesystem::directory_iterator;

struct Meaning {
  std::errc error;
  Answer answer;
};
constexpr Meaning MEANINGS[] = {
  {std::errc::no_such_file_or_directory, ABSENT},
  {std::errc::not_a_directory, ABSENT},
  {std::errc::no_space_on_device, FULL},
  {std::errc::file_too_large, FULL},
  {std::errc::text_file_busy, HELD},
  {std::errc::device_or_resource_busy, HELD},
  {std::errc::permission_denied, UNWRITABLE},
  {std::errc::operation_not_permitted, UNWRITABLE},
  {std::errc::is_a_directory, UNWRITABLE},
  {std::errc::read_only_file_system, UNWRITABLE}};

auto told(const std::error_code &refusal) -> Answer {
  if (!refusal) return DONE;
  for (const Meaning &meaning : MEANINGS)
    if (refusal == meaning.error) return meaning.answer;
  return BROKEN;
}

}  // namespace

auto IO::DISK::followed(const String &path) -> String {
  std::error_code refusal;
  if (!std::filesystem::is_symlink(path, refusal)) return SYSTEM::spelled(path);
  const Path own = std::filesystem::weakly_canonical(path, refusal);
  return refusal ? path : own.string();
}

auto IO::DISK::writable(const String &folder) -> Flag {
  std::error_code refusal;
  Path nearest = std::filesystem::absolute(folder, refusal);
  while (!std::filesystem::exists(nearest, refusal)) {
    if (nearest == nearest.parent_path()) return false;
    nearest = nearest.parent_path();
  }
  return std::filesystem::is_directory(nearest, refusal) &&
         SYSTEM::allowed(nearest.string());
}

auto IO::DISK::ready(const String &folder) -> Answer {
  if (folder.empty()) return ABSENT;
  std::error_code refusal;
  std::filesystem::create_directories(folder, refusal);
  return ::told(refusal);
}

auto IO::DISK::list(const String &folder, const String &ending)
  -> Vector<String> {
  Vector<String> names;
  std::error_code refusal;
  for (Folder at(folder, refusal); !refusal && at != Folder();
       at.increment(refusal)) {
    const String name = at->path().filename().string();
    if (name.ends_with(ending)) names.push_back(name);
  }
  std::ranges::sort(names);
  return names;
}

auto IO::DISK::rename(const String &from, const String &to) -> Answer {
  if (SYSTEM::failing() == WRITE) return UNWRITABLE;
  return SYSTEM::rename(from, to);
}

auto IO::DISK::remove(const String &path) -> Answer {
  std::error_code refusal;
  const Flag gone = std::filesystem::remove(path, refusal);
  if (refusal) return ::told(refusal);
  return gone ? DONE : ABSENT;
}
