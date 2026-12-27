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
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <island/audio/audio.answers.hpp>
#include <common.hpp>

namespace {

using Descriptor = int;
constexpr Descriptor SHUT = -1;

auto stated(STRING::Hot name) -> String {
  const Char *value = std::getenv(name);
  return value == nullptr ? String() : String(value);
}

auto served(const String &path) -> Flag {
  sockaddr_un place = {};
  place.sun_family = AF_UNIX;
  if (path.size() >= sizeof(place.sun_path)) return false;
  std::ranges::copy(path, place.sun_path);
  const Descriptor line = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
  if (line == SHUT) return false;
  const Flag taken =
    connect(line, reinterpret_cast<sockaddr *>(&place), sizeof(place)) == 0;
  ::close(line);
  return taken;
}

}  // namespace

static constexpr int OLDEST = 4;

auto AUDIO::BACKEND::ANSWERS::pipewire() -> Flag {
  const Library library("libpipewire-0.3.so.0");
  if (!library.stands()) return false;
  const auto version =
    library.find<const Char *(*)()>("pw_get_library_version");
  int major = 0, minor = 0;
  if (
    version == nullptr || std::sscanf(version(), "%d.%d", &major, &minor) != 2)
    return false;
  if (major < 1 || (major == 1 && minor < ::OLDEST)) return false;
  const String remote = ::stated("PIPEWIRE_REMOTE");
  if (!remote.empty()) return true;
  const String home = ::stated("PIPEWIRE_RUNTIME_DIR");
  return ::served(
    (home.empty() ? ::stated("XDG_RUNTIME_DIR") : home) + "/pipewire-0");
}

auto AUDIO::BACKEND::ANSWERS::pulseaudio() -> Flag {
  if (!Library("libpulse.so.0").stands()) return false;
  if (!::stated("PULSE_SERVER").empty()) return true;
  const String home = ::stated("PULSE_RUNTIME_PATH");
  return ::served(
    (home.empty() ? ::stated("XDG_RUNTIME_DIR") + "/pulse" : home) + "/native");
}
