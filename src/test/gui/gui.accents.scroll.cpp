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

void accented() {
  RUN::write("éééééééééé");
  RUN::press(END);
  RUN::look("fits");
  RUN::write("àbçdéfghîjklmñôp");
  RUN::press(END);
  RUN::look("follows");
  RUN::click(4.0f);
  RUN::look("lands");
  RUN::over(4.0f, true);
  RUN::look("grabs");
  RUN::over(-2.0f, true);
  RUN::look("sweeps");
  RUN::over(-2.0f, false);
  RUN::look("kept");
}
