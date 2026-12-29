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
#include <algorithm>
#include <chrono>
#include <functional>
#include <island/window/backend.hpp>
#include <iostream>
#include <thread>

namespace {

constexpr int WIDTH = 320, HEIGHT = 240;
constexpr int WIDER = 400, HIGHER = 300;
constexpr int VAST = 100000;
constexpr Whole LOOKS = 50;
constexpr std::chrono::milliseconds BEAT(20);

struct Size {
  int w = 0, h = 0;
  auto operator==(const Size &) const -> bool = default;
};

auto check(STRING::Hot name, Flag ok) -> Status {
  std::cout << (ok ? "PASS " : "FAIL ") << name << std::endl;
  return ok ? 0 : 1;
}

auto stood() -> Size {
  WINDOW::poll();
  Size size;
  WINDOW::GET::size(&size.w, &size.h);
  return size;
}

auto became(const std::function<Flag(const Size &)> &wanted) -> Flag {
  for (Whole look = 0; look < LOOKS; look += 1) {
    if (wanted(stood())) return true;
    std::this_thread::sleep_for(BEAT);
  }
  return false;
}

auto kept(const Size &size) -> Flag {
  return !became([&](const Size &now) { return now != size; });
}

auto walked() -> Status {
  const Size first = {WIDTH, HEIGHT}, wide = {WIDER, HEIGHT};
  const Size high = {WIDER, HIGHER};
  Status status = check(
    "the window opens", became([&](const Size &now) { return now == first; }));
  WINDOW::least(WIDTH / 2, HEIGHT / 2);
  status |= check("a larger window keeps its size", kept(first));
  WINDOW::least(WIDER, HEIGHT / 2);
  status |= check(
    "a narrow one grows, in its width alone",
    became([&](const Size &now) { return now == wide; }));
  WINDOW::least(WIDER, HIGHER);
  status |= check("a low one in its height", became([&](const Size &now) {
                    return now == high;
                  }));
  WINDOW::least(0, 0);
  status |= check("without a limit nothing changes", kept(high));
  WINDOW::least(VAST, VAST);
  status |= check(
    "a size beyond the monitor is held to it",
    became([&](const Size &now) { return now.w > high.w && now.h > high.h; }) &&
      std::max(stood().w, stood().h) < VAST);
  return status;
}

}  // namespace

auto main() -> int {
  WINDOW::least(WIDER, HIGHER);
  WINDOW::visible = false;
  WINDOW::initialize();
  WINDOW::create("least", WIDTH, HEIGHT);
  const Status status = walked();
  WINDOW::destroy();
  return status;
}
