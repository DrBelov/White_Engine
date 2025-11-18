#include "renderer_config.hpp"
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <iostream>

#include <EGL/egl.h>

using namespace common;

const std::map<std::string, renderer::RendererType> RendererConfig::type_map_ = {
    {"cpu", renderer::RendererType::CPU},
    {"software", renderer::RendererType::CPU},
    {"egl", renderer::RendererType::OPENGL_EGL},
    {"opengl", renderer::RendererType::OPENGL_EGL},
    {"gpu", renderer::RendererType::OPENGL_EGL}
};

const std::map<renderer::RendererType, std::string> RendererConfig::string_map_ = {
    {renderer::RendererType::CPU, "cpu"},
    {renderer::RendererType::OPENGL_EGL, "egl"}
};

renderer::RendererType RendererConfig::get_default_renderer_type() {
    // Check if EGL is available, prefer it if so
    if (is_egl_available()) {
        return renderer::RendererType::OPENGL_EGL;
    }
    return renderer::RendererType::CPU;
}

renderer::RendererType RendererConfig::parse_renderer_type(const std::string& type_str) {
    std::string lower_str = type_str;
    std::transform(lower_str.begin(), lower_str.end(), lower_str.begin(), ::tolower);
    
    auto it = type_map_.find(lower_str);
    if (it != type_map_.end()) {
        return it->second;
    }
    
    std::cerr << "Unknown renderer type: " << type_str << ", using CPU renderer" << std::endl;
    return renderer::RendererType::CPU;
}

std::string RendererConfig::renderer_type_to_string(renderer::RendererType type) {
    auto it = string_map_.find(type);
    if (it != string_map_.end()) {
        return it->second;
    }
    return "unknown";
}

renderer::RendererType RendererConfig::get_renderer_from_env(const char* env_var) {
    const char* env_value = std::getenv(env_var);
    if (env_value) {
        return parse_renderer_type(env_value);
    }
    return get_default_renderer_type();
}

renderer::RendererType RendererConfig::get_renderer_from_args(int argc, char* argv[]) {
    for (int i = 1; i < argc - 1; ++i) {
        if (strcmp(argv[i], "--renderer") == 0 || strcmp(argv[i], "-r") == 0) {
            return parse_renderer_type(argv[i + 1]);
        }
    }
    
    // Check environment variable as fallback
    return get_renderer_from_env();
}

bool RendererConfig::is_egl_available() {
    // Try to initialize EGL to check availability
    EGLDisplay display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display == EGL_NO_DISPLAY) {
        return false;
    }
    
    EGLint major, minor;
    if (!eglInitialize(display, &major, &minor)) {
        return false;
    }
    
    eglTerminate(display);
    return true;
}