#ifndef RENDERER_FACTORY_HPP
#define RENDERER_FACTORY_HPP

#include "renderer_interface.hpp"
#include <wayland-client.h>
#include <memory>

namespace renderer {

class RendererFactory {
public:
    RendererFactory() = delete;
    ~RendererFactory() = delete;

    static std::unique_ptr<IRenderer> create_renderer(RendererType type, wl_display *wl_display, wl_surface *wl_surface);
};

}

#endif // RENDERER_FACTORY_HPP