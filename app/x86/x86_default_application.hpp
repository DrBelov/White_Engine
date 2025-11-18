#ifndef X86_DEFAULT_APPLICATION_HPP
#define X86_DEFAULT_APPLICATION_HPP

#include "app/wayland_application.hpp"

namespace app {

class X86DefaultApplication : public base::WaylandApplication {
public:
    X86DefaultApplication(renderer::RendererType renderer_type = renderer::RendererType::OPENGL_EGL);
    ~X86DefaultApplication() override;

protected:
    void bind_additional_globals(void* data, struct wl_registry* registry,
                                uint32_t name, const char* interface, uint32_t version) override;

    void setup() override;
    bool initialize_renderer() override;
    void render_frame(renderer::IRenderer* renderer) override;

private:
    // XDG shell objects
    wl_memory::XdgWmBase    xdg_wm_base_;
    wl_memory::XdgSurface   xdg_surface_;
    wl_memory::XdgToplevel  xdg_toplevel_;
};

}

#endif // X86_DEFAULT_APPLICATION_HPP