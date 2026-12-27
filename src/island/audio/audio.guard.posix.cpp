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
#include <sched.h>
#include <sys/resource.h>

#include <cerrno>
#include <csignal>
#include <island/audio/audio.internal.hpp>
#include <common.hpp>

static void yield(int) {
  const int kept = errno;
  const sched_param none = {};
  sched_setscheduler(0, SCHED_OTHER | SCHED_RESET_ON_FORK, &none);
  AUDIO::BACKEND::leash();
  errno = kept;
}

void AUDIO::BACKEND::leash() {
  rlimit limit = {};
  if (getrlimit(RLIMIT_RTTIME, &limit) != 0) return;
  if (limit.rlim_max == RLIM_INFINITY) return;
  if (limit.rlim_cur <= limit.rlim_max / 2) return;
  limit.rlim_cur = limit.rlim_max / 2;
  setrlimit(RLIMIT_RTTIME, &limit);
}

auto AUDIO::BACKEND::guarded() -> Flag {
  struct sigaction standing = {};
  if (sigaction(SIGXCPU, nullptr, &standing) != 0) return false;
  if (standing.sa_handler == yield) return true;
  if (standing.sa_handler != SIG_DFL) return false;
  struct sigaction ours = {};
  ours.sa_handler = yield;
  ours.sa_flags = SA_RESTART;
  return sigaction(SIGXCPU, &ours, nullptr) == 0;
}
