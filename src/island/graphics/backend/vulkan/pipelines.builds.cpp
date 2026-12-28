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
#include <island.hpp>
#include <island/graphics/backend/vulkan/pipelines.builds.hpp>
#include <threads.hpp>
#include <algorithm>
#include <deque>
#include <exception>
#include <utility>

#if SR_GFX_BACKEND == SR_VULKAN

using namespace GFX::BACKEND::VULKAN;

namespace {
struct Order {
  BUILDS::Work work;
  vk::raii::Pipeline *into = nullptr;
};

std::deque<Order> waiting;

Order held;
vk::raii::Pipeline finished{nullptr};
std::exception_ptr thrown;
THREADS::Signal asked{THREADS::EMPTY};
THREADS::Signal made{THREADS::EMPTY};
Flag busy = false;
THREADS::Worker worker;
}  // namespace

static void work(THREADS::Token token) {
  while (true) {
    asked.acquire();
    if (token.stop_requested()) break;
    try {
      finished = held.work();
    } catch (...) {
      thrown = std::current_exception();
    }
    held.work = {};
    made.release();
  }
}

static void land() {
  busy = false;
  auto *into = std::exchange(held.into, nullptr);
  if (auto error = std::exchange(thrown, nullptr))
    std::rethrow_exception(error);
  if (into != nullptr) *into = std::move(finished);
  finished = nullptr;
}

void BUILDS::order(Work work, vk::raii::Pipeline &into) {
  if (!worker.joinable()) worker = THREADS::Worker(::work);
  waiting.push_back({std::move(work), &into});
  advance();
}

void BUILDS::advance() {
  if (busy && made.try_acquire()) land();
  if (busy || waiting.empty()) return;
  held = std::move(waiting.front());
  waiting.pop_front();
  busy = true;
  asked.release();
}

auto BUILDS::pending(const vk::raii::Pipeline &into) -> Flag {
  const auto same = [&into](const Order &one) { return one.into == &into; };
  return (busy && same(held)) || std::ranges::any_of(waiting, same);
}

void BUILDS::drop(const vk::raii::Pipeline &into) {
  std::erase_if(
    waiting, [&into](const Order &one) { return one.into == &into; });
  if (!busy || held.into != &into) return;
  made.acquire();
  land();
}

void BUILDS::close() {
  waiting.clear();
  if (busy) {
    made.acquire();
    busy = false;
    held.into = nullptr;
    thrown = nullptr;
    finished = nullptr;
  }
  if (!worker.joinable()) return;
  worker.request_stop();
  asked.release();
  worker.join();
}

#endif
