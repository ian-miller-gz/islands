// SPDX-License-Identifier: AGPL-3.0-or-later
// (C) Copyright 2026 - Islands-Engine - Ian Miller, Intermodal Software LLC
//
// A window that is no rectangle. GLFW can make a whole window see-through
// when it is created and has no call for a window cut to a shape while it
// stands, though every platform has one: a surface's input region with a
// picture that is clear elsewhere (Wayland), the shape extension (X11), a
// window region (Win32). The surface, the flag that keeps GLFW from calling
// it opaque at the next resize, and the extension's library are GLFW's
// private state, which is why this file is compiled into the archive
// (carry.cmake) beside carry.c.
#include "internal.h"

#include <stdlib.h>

#if defined(_GLFW_WAYLAND)
#include "wayland-client-protocol.h"

// A surface counts in logical units and the caller in pixels, so each area is
// widened to the whole units it touches.
static void addWayland(struct wl_region* region, const _GLFWwindow* window, const int* area)
{
    const long long width = window->wl.width, height = window->wl.height;
    const long long wide = window->wl.fbWidth, high = window->wl.fbHeight;
    if (wide <= 0 || high <= 0)
        return;

    const int left = (int) (area[0] * width / wide);
    const int top = (int) (area[1] * height / high);
    const int right = (int) (((area[0] + area[2]) * width + wide - 1) / wide);
    const int bottom = (int) (((area[1] + area[3]) * height + high - 1) / high);
    wl_region_add(region, left, top, right - left, bottom - top);
}

static int outlineWayland(_GLFWwindow* window, const int* areas, int count)
{
    struct wl_region* region = wl_compositor_create_region(_glfw.wl.compositor);
    if (!region)
        return 0;

    window->wl.transparent = count > 0;
    if (count > 0)
    {
        for (int i = 0; i < count; i++)
            addWayland(region, window, areas + 4 * i);
        wl_surface_set_opaque_region(window->wl.surface, NULL);
        wl_surface_set_input_region(window->wl.surface, region);
    }
    else
    {
        wl_region_add(region, 0, 0, window->wl.width, window->wl.height);
        wl_surface_set_opaque_region(window->wl.surface, region);
        wl_surface_set_input_region(window->wl.surface, NULL);
    }

    wl_region_destroy(region);
    return 2;
}
#endif

#if defined(_GLFW_X11)
typedef void (* PFN_XShapeCombineRectangles)(Display*,Window,int,int,int,XRectangle*,int,int,int);

static int outlineX11(_GLFWwindow* window, const int* areas, int count)
{
    static PFN_XShapeCombineRectangles combine = NULL;
    if (!_glfw.x11.xshape.available)
        return 0;
    if (!combine)
        combine = (PFN_XShapeCombineRectangles)
            _glfwPlatformGetModuleSymbol(_glfw.x11.xshape.handle, "XShapeCombineRectangles");
    if (!combine)
        return 0;

    if (count > 0)
    {
        XRectangle* rects = calloc(count, sizeof(XRectangle));
        if (!rects)
            return 0;
        for (int i = 0; i < count; i++)
        {
            rects[i].x = (short) areas[4 * i];
            rects[i].y = (short) areas[4 * i + 1];
            rects[i].width = (unsigned short) areas[4 * i + 2];
            rects[i].height = (unsigned short) areas[4 * i + 3];
        }
        combine(_glfw.x11.display, window->x11.handle,
                ShapeBounding, 0, 0, rects, count, ShapeSet, Unsorted);
        free(rects);
    }
    else
        XShapeCombineMask(_glfw.x11.display, window->x11.handle,
                          ShapeBounding, 0, 0, None, ShapeSet);

    XFlush(_glfw.x11.display);
    return 1;
}
#endif

#if defined(_GLFW_WIN32)
// A region counts from the corner of the whole window, frame and all.
static int outlineWin32(_GLFWwindow* window, const int* areas, int count)
{
    if (count <= 0)
        return SetWindowRgn(window->win32.handle, NULL, TRUE) ? 1 : 0;

    RECT frame = { 0 };
    POINT corner = { 0 };
    HRGN region = CreateRectRgn(0, 0, 0, 0);
    GetWindowRect(window->win32.handle, &frame);
    ClientToScreen(window->win32.handle, &corner);
    const int x = corner.x - frame.left, y = corner.y - frame.top;

    for (int i = 0; i < count; i++)
    {
        const int* area = areas + 4 * i;
        HRGN part = CreateRectRgn(x + area[0], y + area[1],
                                  x + area[0] + area[2], y + area[1] + area[3]);
        CombineRgn(region, region, part, RGN_OR);
        DeleteObject(part);
    }

    // The system owns the region from here on, unless it refuses it.
    if (SetWindowRgn(window->win32.handle, region, TRUE))
        return 1;
    DeleteObject(region);
    return 0;
}
#endif

// Cut the window to `count` areas of x, y, width and height in pixels of its
// drawable surface; none gives the whole window back. Answers 0 where nothing
// is cut, 1 where the platform cuts, and 2 where it shows what lies behind
// wherever the window's own picture is clear, which is then the caller's to
// leave so (Wayland).
int islandsOutlineWindow(GLFWwindow* handle, const int* areas, int count)
{
    _GLFWwindow* window = (_GLFWwindow*) handle;
    if (!window)
        return 0;

#if defined(_GLFW_WAYLAND)
    if (_glfw.platform.platformID == GLFW_PLATFORM_WAYLAND)
        return outlineWayland(window, areas, count);
#endif
#if defined(_GLFW_X11)
    if (_glfw.platform.platformID == GLFW_PLATFORM_X11)
        return outlineX11(window, areas, count);
#endif
#if defined(_GLFW_WIN32)
    if (_glfw.platform.platformID == GLFW_PLATFORM_WIN32)
        return outlineWin32(window, areas, count);
#endif
    return 0;
}
