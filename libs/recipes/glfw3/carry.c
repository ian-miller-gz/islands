// SPDX-License-Identifier: AGPL-3.0-or-later
// (C) Copyright 2026 - Islands-Engine - Ian Miller, Intermodal Software LLC
//
// The window carry GLFW has no public door for. A Wayland client may not
// place its own window: the compositor moves it, on the client's ask, for
// as long as the pointer button that grabbed it stays down
// (xdg_toplevel.move). GLFW asks exactly that for the title bar it draws
// itself and offers the ask to nobody else, so a window that draws its own
// title strip (WINDOW::BACKEND::drag) could not be carried. The toplevel,
// the seat and the press's serial are GLFW's private state, which is why
// this file is compiled into the archive (carry.cmake) and not into the
// engine.
#include "internal.h"

#if defined(_GLFW_WAYLAND)
#include "xdg-shell-client-protocol.h"
#endif

// Hand the window to the compositor to carry: 1 when the ask went out, 0
// where the platform lets the client place its window itself (X11, Win32)
// and the caller moves it. The compositor takes the pointer for the carry
// and reports no release to the client, so the button is released here;
// a caller that waits for the release would otherwise wait forever.
int islandsCarryWindow(GLFWwindow* handle)
{
#if defined(_GLFW_WAYLAND)
    _GLFWwindow* window = (_GLFWwindow*) handle;
    struct xdg_toplevel* toplevel = NULL;

    if (!window || _glfw.platform.platformID != GLFW_PLATFORM_WAYLAND)
        return 0;

    if (window->wl.libdecor.frame)
        toplevel = libdecor_frame_get_xdg_toplevel(window->wl.libdecor.frame);
    else
        toplevel = window->wl.xdg.toplevel;

    if (!toplevel || !_glfw.wl.seat)
        return 0;

    xdg_toplevel_move(toplevel, _glfw.wl.seat, _glfw.wl.serial);
    _glfwInputMouseClick(window, GLFW_MOUSE_BUTTON_LEFT, GLFW_RELEASE, 0);
    return 1;
#else
    (void) handle;
    return 0;
#endif
}
