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
#include <island/gui/events.internal.hpp>

namespace STATE = GUI::STATE;

void GUI::record(Document &entry, const INPUT::KEYS::Event &event) {
  entry.keyed = event;
}

auto GUI::GET::passed(Handle document) -> INPUT::KEYS::Event {
  if (!live(document)) return {};
  auto &entry = STATE::documents[document];
  const auto passed = entry.passed;
  entry.passed = {};
  return passed;
}

auto GUI::GET::keyed(Handle document) -> INPUT::KEYS::Event {
  if (!live(document)) return {};
  auto &entry = STATE::documents[document];
  const auto keyed = entry.keyed;
  entry.keyed = {};
  return keyed;
}
