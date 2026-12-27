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
#include <test/gui/gui.run.hpp>

using namespace INPUT::KEYS;

void stepped() {
  RUN::turn("name", 8.0f, 20.0f);
  GUI::edit(RUN::sheet(), "name");
  RUN::write(" café-bar  ñ");
  RUN::press(HOME);
  RUN::look("home");
  for (const auto name :
       {"ahead 1", "ahead 2", "ahead 3", "ahead 4", "ahead 5"}) {
    RUN::press(RIGHT, false, true);
    RUN::look(name);
  }
  for (const auto name : {"back 1", "back 2"}) {
    RUN::press(LEFT, true, true);
    RUN::look(name);
  }
}
