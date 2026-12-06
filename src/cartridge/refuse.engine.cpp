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
#include <cartridge/manifest.hpp>
#include <cartridge/manifest.internal.hpp>

namespace {
constexpr Whole PARTS = 3;
constexpr Char DOT = '.';

auto patch(const String &text) -> Vector<Whole> {
  const Vector<String> parts = STRING::split(text, DOT);
  if (parts.size() != PARTS) return {};
  Vector<Whole> numbers;
  for (const auto &part : parts) numbers.push_back(STRING::number<Whole>(part));
  return numbers;
}
}  // namespace

auto CARTRIDGE::MANIFEST::hold(
  const Manifest &manifest, LOGGER::Category &logger) -> Status {
  const Vector<Whole> stated = ::patch(manifest.engine);
  if (stated.empty() || stated <= ::patch(ENGINE::VERSION)) return 0;
  logger.error(
    "needs engine " + manifest.engine + ", this is " + String(ENGINE::VERSION));
  return 1;
}
