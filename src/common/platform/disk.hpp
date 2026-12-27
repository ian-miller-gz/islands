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
#pragma once

#include <common/disk.hpp>

namespace IO::DISK::SYSTEM {

enum Way { READING, MAKING, APPENDING };

auto answered(Answer refused) -> Answer;

auto open(const String &path, Way way, Handle &handle) -> Answer;

auto lock(Handle handle, Flag shared = false) -> Answer;

auto read(Handle handle, Vector<Byte> &bytes, Whole most) -> Answer;

auto write(Handle handle, const Byte *bytes, Whole count) -> Answer;

auto sync(Handle handle) -> Answer;

auto cut(Handle handle, Whole size) -> Answer;

auto stand(Handle handle, Stand &stand) -> Answer;

auto rename(const String &from, const String &to) -> Answer;

void settle(const String &path);

auto same(Handle handle, const String &path) -> Flag;

auto spelled(const String &path) -> String;

auto allowed(const String &folder) -> Flag;

void permit(Handle handle, const String &path);

void close(Handle &handle);

auto failing() -> Failure;

}  // namespace IO::DISK::SYSTEM
