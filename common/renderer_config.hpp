#ifndef RENDERER_CONFIG_HPP
#define RENDERER_CONFIG_HPP

#include "renderer/renderer_interface.hpp"
#include <string>
#include <map>

namespace common {

class RendererConfig {
public:
    static renderer::RendererType get_default_renderer_type();
    static renderer::RendererType parse_renderer_type(const std::string& type_str);
    static std::string renderer_type_to_string(renderer::RendererType type);
    
    static renderer::RendererType get_renderer_from_env(const char* env_var = "WAYLAND_RENDERER");
    static renderer::RendererType get_renderer_from_args(int argc, char* argv[]);
    
    static bool is_egl_available();
    
private:
    static const std::map<std::string, renderer::RendererType> type_map_;
    static const std::map<renderer::RendererType, std::string> string_map_;
};

}

#endif // RENDERER_CONFIG_HPP