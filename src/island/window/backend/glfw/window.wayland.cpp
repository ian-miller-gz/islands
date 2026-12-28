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
#include <island.hpp>
#include <island/window/backend.hpp>

#if SR_WINDOW_BACKEND == SR_GLFW
#include <island/window/backend/glfw/window.internal.hpp>
#include <island/window/backend/glfw/window.wayland.internal.hpp>

#include <dlfcn.h>

namespace {

using WINDOW::BACKEND::GLFW::WAYLAND::Library;
using WINDOW::BACKEND::GLFW::WAYLAND::Pointer;

constexpr STRING::Hot LIBRARY = "libwayland-client.so.0";

template <typename Function>
auto found(Pointer from, STRING::Hot name, Function &function) -> Flag {
  function = reinterpret_cast<Function>(dlsym(from, name));
  return function != nullptr;
}

auto opened(Library &library) -> Flag {
  Pointer from = dlopen(LIBRARY, RTLD_LAZY | RTLD_LOCAL);
  return from != nullptr &&
         found(from, "wl_display_create_queue", library.create) &&
         found(from, "wl_display_roundtrip_queue", library.roundtrip) &&
         found(from, "wl_display_dispatch_queue_pending", library.dispatch) &&
         found(from, "wl_proxy_create_wrapper", library.wrap) &&
         found(from, "wl_proxy_wrapper_destroy", library.unwrap) &&
         found(from, "wl_proxy_set_queue", library.assign) &&
         found(from, "wl_proxy_marshal_constructor", library.construct) &&
         found(from, "wl_proxy_add_listener", library.listen) &&
         found(from, "wl_proxy_destroy", library.destroy) &&
         found(from, "wl_registry_interface", library.registry) &&
         found(from, "wl_seat_interface", library.seat) &&
         found(from, "wl_keyboard_interface", library.keyboard);
}

}  // namespace

auto WINDOW::BACKEND::GLFW::WAYLAND::library() -> const Library * {
  static Library library;
  static const Flag ready = ::opened(library);
  return ready ? &library : nullptr;
}

#endif
