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
#include <island/window/backend.hpp>

#if SR_WINDOW_BACKEND == SR_WEB
#include <test/keyboard/library.web.hpp>

namespace {

using namespace KEYBOARD;

constexpr Whole GHE = 0x433, UPTURN = 0x491, SEMICOLON = ';';

auto lettered() -> Status {
  windows(true);
  third({'U', GHE, {}, UPTURN});
  const Status status =
    check("a letter typed with the right Alt is text", typed(UPTURN));
  windows(false);
  strike({'U', GHE, BOTH});
  return status | check("and by place once that key is up", chorded('U', BOTH));
}

auto signs() -> Status {
  strike({'Q', SEMICOLON, CONTROL});
  Status status = check("a Greek Ctrl+Q goes by place", chorded('Q', CONTROL));
  strike({'Q', SEMICOLON, BOTH});
  status |= check("its sign under both is text", typed(SEMICOLON));
  LIBRARY::key("KeyE", "Dead", BOTH, true);
  return status | check("a dead sign strikes no chord", heard().empty());
}

auto menu() -> Status {
  constexpr STRING::Hot KEY = "ContextMenu";
  LIBRARY::key(KEY, KEY, SHIFT, true);
  LIBRARY::key(KEY, KEY, SHIFT, false);
  return check("the Menu key is told once, at its press", menued(SHIFT));
}

}  // namespace

auto KEYBOARD::apart() -> Status { return ::lettered() | ::signs() | ::menu(); }

#endif
