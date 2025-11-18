#include "renderer_factory.hpp"
#include "egl_renderer.hpp"
#include "renderer/renderer_interface.hpp"

#include <iostream>

using namespace renderer;

std::unique_ptr<IRenderer> RendererFactory::create_renderer(RendererType type, wl_display *wl_display, wl_surface *wl_surface) {
    switch (type) {
        case RendererType::OPENGL_EGL: {
            if (!wl_display) {
                std::cerr << "RendererFactory: Wayland display required for EGL renderer" << std::endl;
                break;
            }

            auto egl_renderer = std::make_unique<EGLRenderer>();
            if (egl_renderer->initialize(wl_display) && egl_renderer->create_window(wl_surface, 1920, 1080)) {
                return std::move(egl_renderer);
            }
            break;
        }

        case RendererType::VULKAN: {
            break;
        }

        default:
            std::cerr << "RendererFactory: Unknown renderer type" << std::endl;
            break;
    }

    return nullptr;
}