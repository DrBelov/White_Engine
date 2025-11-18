#include "wayland_egl_window.hpp"
#include "glad/egl.h"

#include <iostream>

using namespace renderer;

// EGLSurface implementation
WaylandEGLWindow::WaylandEGLWindow()
    : wl_surface_(nullptr)
    , egl_window_(nullptr)
    , egl_display_(EGL_NO_DISPLAY)
    , egl_surface_(EGL_NO_SURFACE)
    , width_(0)
    , height_(0)
    , valid_(false) {
}

WaylandEGLWindow::~WaylandEGLWindow() {
    destroy();
}

bool WaylandEGLWindow::create(struct wl_surface* wl_surface, EGLDisplay egl_display,
                       EGLConfig egl_config, int width, int height) {
    egl_display_ = egl_display;
    wl_surface_ = wl_surface;
    width_ = width;
    height_ = height;

    egl_window_ = wl_egl_window_create(wl_surface_, width_, height_);
    if (!egl_window_) {
        std::cerr << "Failed to create EGL window" << std::endl;
        return false;
    }

    egl_surface_ = eglCreateWindowSurface(egl_display, egl_config,
                                         (EGLNativeWindowType)egl_window_, nullptr);
    if (egl_surface_ == EGL_NO_SURFACE) {
        std::cerr << "Failed to create EGL window surface" << std::endl;
        wl_egl_window_destroy(egl_window_);
        egl_window_ = nullptr;
        return false;
    }

    valid_ = true;
    return true;
}

void WaylandEGLWindow::destroy() {
    if (egl_surface_ != EGL_NO_SURFACE) {
        eglDestroySurface(egl_display_, egl_surface_);
        egl_surface_ = EGL_NO_SURFACE;
    }

    if (egl_window_) {
        wl_egl_window_destroy(egl_window_);
        egl_window_ = nullptr;
    }

    valid_ = false;
}

void WaylandEGLWindow::resize(int width, int height) {
    if (egl_window_ && (width != width_ || height != height_)) {
        width_ = width;
        height_ = height;
        wl_egl_window_resize(egl_window_, width_, height_, 0, 0);
    }
}