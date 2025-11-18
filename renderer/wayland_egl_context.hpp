#ifndef WAYLAND_EGL_CONTEXT_HPP
#define WAYLAND_EGL_CONTEXT_HPP

#include <glad/egl.h>
#include <glad/gles2.h>
#include <wayland-client-protocol.h>
#include <wayland-client.h>
#include <wayland-egl.h>

namespace renderer {

class WaylandEGLContext {
private:
    EGLDisplay  egl_display_;
    EGLConfig   egl_config_;
    EGLContext  egl_context_;

    wl_display      *wl_display_;

    bool initialized_;

public:
    WaylandEGLContext();
    ~WaylandEGLContext();

    bool initialize(wl_display *wl_display);
    void cleanup();

    bool make_current(EGLSurface surface);
    void swap_buffers(EGLSurface surface);

    EGLDisplay get_display() const { return egl_display_; }
    EGLContext get_context() const { return egl_context_; }
    EGLConfig get_config() const { return egl_config_; }

    bool is_initialized() const { return initialized_; }

    void print_all_configs();
    void print_config_info(EGLConfig config, int config_id = -1);

private:
    bool choose_config();
    bool create_context();

    void print_config_attribute(EGLConfig config, EGLint attribute, const char* name);
};

}

#endif // WAYLAND_EGL_CONTEXT_HPP