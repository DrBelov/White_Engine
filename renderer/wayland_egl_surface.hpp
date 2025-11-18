#ifndef WAYLAND_EGL_SURFACE_HPP
#define WAYLAND_EGL_SURFACE_HPP

#include <wayland-client.h>
#include <wayland-egl.h>

namespace renderer {

class WaylandEGLWindow;

// Wrapper around wl_surface
class WaylandEGLSurface {
public:
    WaylandEGLSurface(wl_surface *surf);
    WaylandEGLSurface(const WaylandEGLSurface&) = delete;
    WaylandEGLSurface& operator=(const WaylandEGLSurface&) = delete;
    ~WaylandEGLSurface();

private:
    WaylandEGLWindow    *owner_window_;
    wl_surface          *wl_surface_;
};

}

#endif // WAYLAND_EGL_SURFACE_HPP