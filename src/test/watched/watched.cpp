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
#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

#include <common.hpp>
#include <network/web.hpp>

namespace {
using NETWORK::WEB::Result;
using NETWORK::WEB::Watch;

constexpr STRING::Hot REACH = "http https to 127.0.0.1";
constexpr auto BEAT = std::chrono::milliseconds(5);
constexpr Whole BEATS = 50;
constexpr Whole LATE = 500;

auto check(STRING::Hot name, Flag ok) -> Status {
  std::cout << (ok ? "PASS " : "FAIL ") << name << std::endl;
  return ok ? 0 : 1;
}

auto looked(const String &url, Watch &watch, auto look) -> Result {
  Result result;
  std::atomic<Flag> done = false;
  std::thread transfer([&] {
    result = NETWORK::WEB::get(url, watch);
    done = true;
  });
  while (!done) {
    look();
    std::this_thread::sleep_for(BEAT);
  }
  transfer.join();
  return result;
}

auto whole(const String &origin) -> Status {
  Watch watch;
  Flag midway = false;
  const Result result = looked(origin + "/slow", watch, [&] {
    midway |= watch.received > 0 && watch.received < watch.expected;
  });
  Status status = check("a transfer is seen on its way", midway);
  status |= check("it ends whole", result.ok && !result.body.empty());
  status |= check(
    "with every byte counted", watch.received == result.body.size() &&
                                 watch.expected == result.body.size());
  return status;
}

auto stopped(const String &origin) -> Status {
  Watch watch;
  const Result result = looked(origin + "/slow", watch, [&] {
    if (watch.received > 0) watch.stopped = true;
  });
  Status status = check("a stopped transfer fails", !result.ok);
  status |= check("before its end", watch.received < watch.expected);
  status |= check("and says so", result.error.contains("stopped"));
  return status;
}

auto shortened(const String &origin) -> Status {
  const Result result = NETWORK::WEB::get(origin + "/short");
  return check("an answer cut short is no answer", !result.ok);
}

auto wrapped(const String &origin) -> Status {
  const Result result = NETWORK::WEB::get(origin + "/wrapped");
  return check("a chunk larger than its answer is refused", !result.ok);
}

auto chunked(const String &origin) -> Status {
  const Result result = NETWORK::WEB::get(origin + "/chunked");
  return check(
    "an answer in chunks comes whole",
    result.ok && result.body == "islands!islands!");
}

auto secured(const String &origin) -> Status {
  Watch watch;
  Whole looks = 0;
  const Result result = looked(origin, watch, [&] {
    looks += 1;
    watch.stopped = looks > BEATS;
  });
  Status status = check(
    "a transfer is stopped in its handshake",
    !result.ok && result.error.contains("stopped"));
  status |= check("without waiting for its end", looks < LATE);
  return status;
}
}  // namespace

auto main(int count, char **words) -> int {
  if (count < 3) return 2;
  const String origin = words[1];
  NETWORK::WEB::adopt({REACH});
  return whole(origin) | stopped(origin) | shortened(origin) | chunked(origin) |
         wrapped(origin) | secured(words[2]);
}
