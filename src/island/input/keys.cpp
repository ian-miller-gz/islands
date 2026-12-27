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
#include <island/input.hpp>
#include <optional>
#include <utility>

static Vector<INPUT::KEYS::Event> queued;

static std::optional<Whole> struck;

void INPUT::KEYS::push(const Event &event) {
  if (event.action == TEXT && event.control && event.alt)
    struck = queued.size();
  queued.push_back(event);
}

void INPUT::KEYS::stroke() { struck.reset(); }

void INPUT::KEYS::write(Whole codepoint) {
  if (struck) queued.erase(queued.begin() + *struck);
  struck.reset();
  push({TEXT, codepoint});
}

auto INPUT::KEYS::drain() -> Vector<Event> {
  struck.reset();
  return std::exchange(queued, {});
}

auto INPUT::KEYS::chorded(const Event &event) -> Flag {
  return event.control || event.shift || event.alt;
}
