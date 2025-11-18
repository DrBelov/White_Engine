#ifndef WAYLAND_APPLICATION_HPP
#define WAYLAND_APPLICATION_HPP

#include <string>

#include "common/wayland_client_state.h"
#include "common/wl_memory/wayland_memory.hpp"
#include "renderer/renderer_interface.hpp"

namespace base {

class WaylandApplication {
protected:
    static constexpr int WIDTH = 1920;
    static constexpr int HEIGHT = 1080;

    std::string app_id_;

    // Wayland state
    common::WaylandClientState  state_;
    wl_memory::Callback         wl_frame_callback_;
    wl_memory::Surface          root_surface_;

    // Buffer management
    // std::vector<common::RenderBuffer> buffers_;
    // int current_buffer_ = 0;

    // Renderer management
    std::unique_ptr<renderer::IRenderer> renderer_;

public:
    explicit WaylandApplication(const std::string& app_id,
                               renderer::RendererType renderer_type = renderer::RendererType::NONE);
    virtual ~WaylandApplication();

    void run();

    // Renderer management
    renderer::RendererType  get_current_renderer_type() const;
    renderer::IRenderer*    get_renderer() const { return renderer_.get(); }

protected:
    virtual void create_root_surface();
    virtual void render_frame(renderer::IRenderer* renderer) = 0;
    virtual void bind_additional_globals(void* data, struct wl_registry* registry,
                                      uint32_t name, const char* interface, uint32_t version) = 0;

    // Platform specific initialisation, defined by inheritor
    virtual void setup() = 0;
    virtual bool initialize_renderer() = 0;

    // Virtual event handlers that can be overridden
    virtual void on_pointer_enter(wl_fixed_t surface_x, wl_fixed_t surface_y) {}
    virtual void on_pointer_leave(wl_fixed_t surface_x, wl_fixed_t surface_y) {}
    virtual void on_pointer_motion(wl_fixed_t surface_x, wl_fixed_t surface_y) {}
    virtual void on_pointer_button(uint32_t button, uint32_t state) {}
    virtual void handle_additional_events() {}

public:
    // Wayland callbacks
    static void registry_global(void* data, struct wl_registry* registry,
                                uint32_t name, const char* interface, uint32_t version);
    static void frame_done(void* data, struct wl_callback* cb, uint32_t time);
    static void pointer_enter(void *data, struct wl_pointer *wl_pointer, uint32_t serial,
                              struct wl_surface *surface, wl_fixed_t surface_x, wl_fixed_t surface_y);
    static void pointer_leave(void *data, struct wl_pointer *wl_pointer, uint32_t serial,
                                 struct wl_surface *surface);
    static void pointer_motion(void *data, struct wl_pointer *wl_pointer, uint32_t time,
                              wl_fixed_t surface_x, wl_fixed_t surface_y);
    static void pointer_button(void *data, struct wl_pointer *wl_pointer, uint32_t serial,
                              uint32_t time, uint32_t button, uint32_t state);

private:
    void init_wayland();
    void cleanup_renderer();
};

}

#endif // WAYLAND_APPLICATION_HPP