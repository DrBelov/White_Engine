#include "wayland_egl_surface.hpp"

using namespace renderer;

WaylandEGLSurface::WaylandEGLSurface(wl_surface * surf)
    : owner_window_(nullptr), wl_surface_(surf) {}

WaylandEGLSurface::~WaylandEGLSurface() {
}
