#include "wayland_egl_context.hpp"
#include "glad/egl.h"
#include <cstring>
#include <iostream>
#include <vector>

using namespace renderer;

WaylandEGLContext::WaylandEGLContext()
    : egl_display_(EGL_NO_DISPLAY)
    , egl_context_(EGL_NO_CONTEXT)
    , wl_display_(nullptr)
    , initialized_(false) {
}

WaylandEGLContext::~WaylandEGLContext() {
    cleanup();
}

bool WaylandEGLContext::initialize(wl_display* wl_display) {
    if (initialized_) {
        return true;
    }

    if (!gladLoaderLoadEGL(NULL)) return false;

    wl_display_ = wl_display;

    // Now get the actual Wayland EGL display
    egl_display_ = eglGetDisplay((EGLNativeDisplayType)wl_display_);
    if (egl_display_ == EGL_NO_DISPLAY) {
        std::cerr << "Failed to get EGL display" << std::endl;
        return false;
    }

    EGLint major, minor;
    if (!eglInitialize(egl_display_, &major, &minor)) {
        std::cerr << "Failed to initialize EGL" << std::endl;
        return false;
    }

    // Initialize GLAD EGL loader
    int egl_version = gladLoadEGL(egl_display_, (GLADloadfunc)eglGetProcAddress);
    if (egl_version == 0) {
        std::cerr << "Failed to initialize GLAD EGL loader" << std::endl;
        eglTerminate(egl_display_);
        return false;
    }

    std::cout << "GLAD EGL loader initialized with version "
              << GLAD_VERSION_MAJOR(egl_version) << "."
              << GLAD_VERSION_MINOR(egl_version) << std::endl;

    std::cout << "EGL " << major << "." << minor << " initialized" << std::endl;

    if (!choose_config()) {
        cleanup();
        return false;
    }

    if (!create_context()) {
        cleanup();
        return false;
    }

    initialized_ = true;
    return true;
}


bool WaylandEGLContext::choose_config() {
    const EGLint config_attribs[] = {
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_ALPHA_SIZE, 8,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_NONE
    };

    EGLint num_configs;
    if (!eglChooseConfig(egl_display_, config_attribs, &egl_config_, 1, &num_configs)) {
        std::cerr << "Failed to choose EGL config" << std::endl;
        return false;
    }

    if (num_configs == 0) {
        std::cerr << "No suitable EGL configs found" << std::endl;
        return false;
    }

    return true;
}

bool WaylandEGLContext::create_context() {
    if (!eglBindAPI(EGL_OPENGL_ES_API)) {
        std::cerr << "Failed to bind OpenGL ES API" << std::endl;
        return false;
    }

    const EGLint context_attribs[] = {
        EGL_CONTEXT_CLIENT_VERSION, 2,
        EGL_NONE
    };

    egl_context_ = eglCreateContext(egl_display_, egl_config_, EGL_NO_CONTEXT, context_attribs);
    if (egl_context_ == EGL_NO_CONTEXT) {
        std::cerr << "Failed to create EGL context" << std::endl;
        return false;
    }

    return true;
}

void WaylandEGLContext::cleanup() {
    if (egl_context_ != EGL_NO_CONTEXT) {
        eglDestroyContext(egl_display_, egl_context_);
        egl_context_ = EGL_NO_CONTEXT;
    }

    if (egl_display_ != EGL_NO_DISPLAY) {
        eglTerminate(egl_display_);
        egl_display_ = EGL_NO_DISPLAY;
    }

    initialized_ = false;
}

bool WaylandEGLContext::make_current(EGLSurface surface) {
    return eglMakeCurrent(egl_display_, surface, surface, egl_context_) == EGL_TRUE;
}

void WaylandEGLContext::swap_buffers(EGLSurface surface) {
    eglSwapBuffers(egl_display_, surface);
}

//===========================================================================================================================================
//===========================================================================================================================================

void WaylandEGLContext::print_all_configs() {
    // if (!initialized_) {
    //     std::cerr << "EGL not initialized. Cannot print configs." << std::endl;
    //     return;
    // }

    EGLint num_configs;
    if (!eglGetConfigs(egl_display_, nullptr, 0, &num_configs)) {
        std::cerr << "Failed to get EGL config count" << std::endl;
        return;
    }

    std::vector<EGLConfig> configs(num_configs);
    if (!eglGetConfigs(egl_display_, configs.data(), num_configs, &num_configs)) {
        std::cerr << "Failed to get EGL configs" << std::endl;
        return;
    }

    std::cout << "\n=== EGL Configuration Report ===" << std::endl;
    std::cout << "Total configurations available: " << num_configs << std::endl;
    std::cout << "=================================" << std::endl;

    for (int i = 0; i < num_configs; i++) {
        std::cout << "\n--- Config " << i << " ---" << std::endl;
        print_config_info(configs[i], i);
    }

    std::cout << "\n=== Currently Selected Config ===" << std::endl;
    print_config_info(egl_config_);
    std::cout << "=================================" << std::endl;
}

void WaylandEGLContext::print_config_info(EGLConfig config, int config_id) {
    // if (!initialized_) {
    //     std::cerr << "EGL not initialized. Cannot print config info." << std::endl;
    //     return;
    // }

    if (config_id >= 0) {
        std::cout << "Configuration ID: " << config_id << std::endl;
    }

    print_config_attribute(config, EGL_BUFFER_SIZE, "Buffer Size");
    print_config_attribute(config, EGL_RED_SIZE, "Red Size");
    print_config_attribute(config, EGL_GREEN_SIZE, "Green Size");
    print_config_attribute(config, EGL_BLUE_SIZE, "Blue Size");
    print_config_attribute(config, EGL_ALPHA_SIZE, "Alpha Size");
    print_config_attribute(config, EGL_DEPTH_SIZE, "Depth Size");
    print_config_attribute(config, EGL_STENCIL_SIZE, "Stencil Size");
    print_config_attribute(config, EGL_SAMPLES, "Samples");
    print_config_attribute(config, EGL_SAMPLE_BUFFERS, "Sample Buffers");

    EGLint surface_type;
    if (eglGetConfigAttrib(egl_display_, config, EGL_SURFACE_TYPE, &surface_type)) {
        std::cout << "Surface Types: ";
        if (surface_type & EGL_WINDOW_BIT) std::cout << "WINDOW ";
        if (surface_type & EGL_PBUFFER_BIT) std::cout << "PBUFFER ";
        if (surface_type & EGL_PIXMAP_BIT) std::cout << "PIXMAP ";
        std::cout << std::endl;
    }

    EGLint renderable_type;
    if (eglGetConfigAttrib(egl_display_, config, EGL_RENDERABLE_TYPE, &renderable_type)) {
        std::cout << "Renderable Types: ";
        if (renderable_type & EGL_OPENGL_BIT) std::cout << "OPENGL ";
        if (renderable_type & EGL_OPENGL_ES_BIT) std::cout << "OPENGL_ES ";
        if (renderable_type & EGL_OPENGL_ES2_BIT) std::cout << "OPENGL_ES2 ";
        if (renderable_type & EGL_OPENGL_ES3_BIT) std::cout << "OPENGL_ES3 ";
        if (renderable_type & EGL_OPENVG_BIT) std::cout << "OPENVG ";
        std::cout << std::endl;
    }

    print_config_attribute(config, EGL_CONFIG_ID, "Config ID");
    print_config_attribute(config, EGL_LEVEL, "Level");
    print_config_attribute(config, EGL_MAX_PBUFFER_WIDTH, "Max PBuffer Width");
    print_config_attribute(config, EGL_MAX_PBUFFER_HEIGHT, "Max PBuffer Height");
    print_config_attribute(config, EGL_MAX_PBUFFER_PIXELS, "Max PBuffer Pixels");
    print_config_attribute(config, EGL_NATIVE_RENDERABLE, "Native Renderable");
    print_config_attribute(config, EGL_NATIVE_VISUAL_ID, "Native Visual ID");
    print_config_attribute(config, EGL_NATIVE_VISUAL_TYPE, "Native Visual Type");

    EGLint transparent_type;
    if (eglGetConfigAttrib(egl_display_, config, EGL_TRANSPARENT_TYPE, &transparent_type)) {
        std::cout << "Transparent Type: ";
        switch (transparent_type) {
            case EGL_NONE:
                std::cout << "NONE";
                break;
            case EGL_TRANSPARENT_RGB:
                std::cout << "TRANSPARENT_RGB";
                break;
            default:
                std::cout << "UNKNOWN (" << transparent_type << ")";
                break;
        }
        std::cout << std::endl;
    }

    if (transparent_type == EGL_TRANSPARENT_RGB) {
        print_config_attribute(config, EGL_TRANSPARENT_RED_VALUE, "Transparent Red Value");
        print_config_attribute(config, EGL_TRANSPARENT_GREEN_VALUE, "Transparent Green Value");
        print_config_attribute(config, EGL_TRANSPARENT_BLUE_VALUE, "Transparent Blue Value");
    }

    print_config_attribute(config, EGL_MIN_SWAP_INTERVAL, "Min Swap Interval");
    print_config_attribute(config, EGL_MAX_SWAP_INTERVAL, "Max Swap Interval");

    EGLint color_buffer_type;
    if (eglGetConfigAttrib(egl_display_, config, EGL_COLOR_BUFFER_TYPE, &color_buffer_type)) {
        std::cout << "Color Buffer Type: ";
        switch (color_buffer_type) {
            case EGL_RGB_BUFFER:
                std::cout << "RGB_BUFFER";
                break;
            case EGL_LUMINANCE_BUFFER:
                std::cout << "LUMINANCE_BUFFER";
                break;
            default:
                std::cout << "UNKNOWN (" << color_buffer_type << ")";
                break;
        }
        std::cout << std::endl;
    }

    EGLint config_caveat;
    if (eglGetConfigAttrib(egl_display_, config, EGL_CONFIG_CAVEAT, &config_caveat)) {
        std::cout << "Config Caveat: ";
        switch (config_caveat) {
            case EGL_NONE:
                std::cout << "NONE";
                break;
            case EGL_SLOW_CONFIG:
                std::cout << "SLOW_CONFIG";
                break;
            case EGL_NON_CONFORMANT_CONFIG:
                std::cout << "NON_CONFORMANT_CONFIG";
                break;
            default:
                std::cout << "UNKNOWN (" << config_caveat << ")";
                break;
        }
        std::cout << std::endl;
    }
}

void WaylandEGLContext::print_config_attribute(EGLConfig config, EGLint attribute, const char* name) {
    EGLint value;
    if (eglGetConfigAttrib(egl_display_, config, attribute, &value)) {
        std::cout << name << ": " << value << std::endl;
    }
}