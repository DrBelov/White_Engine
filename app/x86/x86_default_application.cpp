#include "x86_default_application.hpp"

#include <cstring>
#include <stdexcept>

#include "common/wl_memory/wayland_memory.hpp"
#include "renderer/renderer_factory.hpp"

#include "xdg-shell-client-protocol.h"

using namespace app;

namespace {
    // XDG surface configure callback
    void xdg_surface_configure(void *data, struct xdg_surface *xdg_surface, uint32_t serial) {
        X86DefaultApplication* app = static_cast<X86DefaultApplication*>(data);
        xdg_surface_ack_configure(xdg_surface, serial);
    }

    const struct xdg_surface_listener surface_listener = {
        .configure = xdg_surface_configure,
    };

    // XDG toplevel configure callback
    void xdg_toplevel_configure(void *data, struct xdg_toplevel *xdg_toplevel,
                                int32_t width, int32_t height, struct wl_array *states) {
        // Handle toplevel configuration events
        // The window manager will send size and state information here
    }

    void xdg_toplevel_close(void *data, struct xdg_toplevel *xdg_toplevel) {
        // Handle close request from window manager
        // For now, we'll just acknowledge it
    }

    void xdg_toplevel_configure_bounds(void *data, struct xdg_toplevel *xdg_toplevel,
                                       int32_t width, int32_t height) {
        // Handle configure bounds (optional, newer protocol versions)
    }

    void xdg_toplevel_wm_capabilities(void *data, struct xdg_toplevel *xdg_toplevel,
                                      struct wl_array *capabilities) {
        // Handle window manager capabilities (optional, newer protocol versions)
    }

    const struct xdg_toplevel_listener toplevel_listener = {
        .configure = xdg_toplevel_configure,
        .close = xdg_toplevel_close,
        .configure_bounds = xdg_toplevel_configure_bounds,
        .wm_capabilities = xdg_toplevel_wm_capabilities,
    };

    // XDG wm base ping callback
    void xdg_wm_base_ping(void *data, struct xdg_wm_base *xdg_wm_base, uint32_t serial) {
        xdg_wm_base_pong(xdg_wm_base, serial);
    }

    const struct xdg_wm_base_listener wm_base_listener = {
        .ping = xdg_wm_base_ping,
    };
}

X86DefaultApplication::X86DefaultApplication(renderer::RendererType renderer_type)
    : WaylandApplication("x86_default", renderer_type) {
}

X86DefaultApplication::~X86DefaultApplication() {
}

void X86DefaultApplication::bind_additional_globals(void* data, struct wl_registry* registry,
                                                   uint32_t name, const char* interface, uint32_t version) {
    auto* app = static_cast<WaylandApplication*>(data);

    if (strcmp(interface, xdg_wm_base_interface.name) == 0) {
        xdg_wm_base_ = wl_memory::bind_registry<xdg_wm_base>(registry, name, version);

        xdg_wm_base_add_listener(xdg_wm_base_.get(), &wm_base_listener, this);
    }
}

void X86DefaultApplication::setup() {
    // Create XDG surface
    xdg_surface_ = wl_memory::wrap(xdg_wm_base_get_xdg_surface(xdg_wm_base_.get(), root_surface_.get()));
    xdg_surface_add_listener(xdg_surface_.get(), &surface_listener, this);

    // Create XDG toplevel
    xdg_toplevel_ = wl_memory::wrap(xdg_surface_get_toplevel(xdg_surface_.get()));

    // Add toplevel listener to handle window manager events
    xdg_toplevel_add_listener(xdg_toplevel_.get(), &toplevel_listener, this);

    // Set window title and app ID
    xdg_toplevel_set_title(xdg_toplevel_.get(), "X86 Default Application");
    xdg_toplevel_set_app_id(xdg_toplevel_.get(), "x86-default-app");

    // Renderer initialization
    if (!initialize_renderer()) {
        throw std::runtime_error("Failed to initialize renderer");
    }

    // Commit the surface to trigger configure event
    wl_surface_commit(root_surface_.get());
    frame_done(this, wl_frame_callback_.get(), 0);
}

bool X86DefaultApplication::initialize_renderer() {
    renderer_ = renderer::RendererFactory::create_renderer(renderer::RendererType::OPENGL_EGL,
        state_.wl_display.get(), root_surface_.get());

    return renderer_ != nullptr;
}

void X86DefaultApplication::render_frame(renderer::IRenderer* renderer) {
    if (!renderer) {
        return;
    }

    if (renderer->get_type() == renderer::RendererType::OPENGL_EGL) {
        renderer->render();
    }
}