#ifndef WAYLAND_EGL_WINDOW_HPP
#define WAYLAND_EGL_WINDOW_HPP

#include "renderer/wayland_egl_surface.hpp"
#include <glad/egl.h>
#include <glad/gles2.h>
#include <wayland-client.h>
#include <wayland-egl.h>

namespace renderer {

class WaylandEGLWindow {
private:
    wl_surface    *wl_surface_;
    wl_egl_window *egl_window_;

    EGLDisplay egl_display_;
    EGLSurface egl_surface_;

    int width_;
    int height_;
    bool valid_;

public:
    WaylandEGLWindow();
    WaylandEGLWindow(const WaylandEGLWindow&) = delete;
    WaylandEGLWindow& operator=(const WaylandEGLWindow&) = delete;
    ~WaylandEGLWindow();

    bool create(struct wl_surface* wl_surface, EGLDisplay egl_display,
                EGLConfig egl_config, int width, int height);
    void destroy();

    void resize(int width, int height);

    EGLSurface get_surface() const { return egl_surface_; }
    bool is_valid() const { return valid_; }

    int get_width() const { return width_; }
    int get_height() const { return height_; }
};

}

#endif // WAYLAND_EGL_WINDOW_HPP