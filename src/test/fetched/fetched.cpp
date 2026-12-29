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
#include <iostream>
#include <network.hpp>

namespace {
constexpr Whole FOUND = 200;
constexpr int USAGE = 2;
}  // namespace

auto main(int count, char **words) -> int {
  if (count != 3) return USAGE;
  NETWORK::WEB::adopt({words[1]});
  const NETWORK::WEB::Result result = NETWORK::WEB::get(words[2]);
  std::cout << result.status << " " << result.body.size() << " "
            << NETWORK::SEAL::digest(result.body) << " " << result.error
            << std::endl;
  return result.ok && result.status == FOUND ? 0 : 1;
}
