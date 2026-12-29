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
#include <common.hpp>
#include <common/platform/console.hpp>

#include <cstdio>

#define NOMINMAX
#define NOUSER
#include <windows.h>

namespace {
constexpr STRING::Hot SINK = "NUL";
constexpr DWORD ALONE = 1;

struct Stream {
  std::FILE *file;
  DWORD standard;
  STRING::Hot mode;
};

auto shown(const Stream &stream) -> Flag {
  return ::GetFileType(::GetStdHandle(stream.standard)) == FILE_TYPE_CHAR;
}
}  // namespace

void COMMON::PLATFORM::withdraw() {
  DWORD process = 0;
  if (::GetConsoleProcessList(&process, 1) != ::ALONE) return;
  const Stream streams[] = {
    {stdin, STD_INPUT_HANDLE, "r"},
    {stdout, STD_OUTPUT_HANDLE, "w"},
    {stderr, STD_ERROR_HANDLE, "w"}};
  for (const Stream &stream : streams)
    if (::shown(stream)) std::freopen(::SINK, stream.mode, stream.file);
  ::FreeConsole();
}
