// SPDX-License-Identifier: AGPL-3.0-or-later
// (C) Copyright 2026 - Islands-Engine - Ian Miller
//
// The monitor a window stands on, where GLFW cannot be asked. A Wayland
// client is never told where its window is, so the place GLFW's public
// calls answer with cannot be matched against the monitors' rects. The
// compositor does say which outputs the window's surface has entered, and
// GLFW keeps that list privately for the buffer scale, which is why this
// file is compiled into the archive (carry.cmake) beside carry.c.
#include "internal.h"

#if defined(_GLFW_WAYLAND)
#include "wayland-client-protocol.h"
#endif

// The monitor the window entered last and still stands on, NULL where the
// platform tells the client its window's place (X11, Win32) and the caller
// works the monitor out from that, or before the surface has entered any.
GLFWmonitor* islandsWindowMonitor(GLFWwindow* handle)
{
#if defined(_GLFW_WAYLAND)
    _GLFWwindow* window = (_GLFWwindow*) handle;

    if (!window || _glfw.platform.platformID != GLFW_PLATFORM_WAYLAND)
        return NULL;
    if (window->wl.outputScaleCount == 0)
        return NULL;

    return (GLFWmonitor*) wl_output_get_user_data(
        window->wl.outputScales[window->wl.outputScaleCount - 1].output);
#else
    (void) handle;
    return NULL;
#endif
}
