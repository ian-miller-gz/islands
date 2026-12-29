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
#pragma once
#include <network/web/native.internal.hpp>

namespace NETWORK::WEB::NATIVE::HTTP {

auto exchange(const Request &request, const Url &target, Watch *watch)
  -> Result;

auto authority(const Url &target) -> String;
auto compose(const Request &request, const Url &target) -> String;
auto interpret(const String &wire, const Url &target, Result &result) -> Flag;
auto unchunk(const String &body, String &whole) -> Flag;

auto told(const String &wire, Watch &watch) -> Flag;

}  // namespace NETWORK::WEB::NATIVE::HTTP
