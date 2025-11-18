#ifndef EGL_RENDERER_HPP
#define EGL_RENDERER_HPP

#include <memory>
#include <unordered_map>

#include "renderer_interface.hpp"
#include "wayland_egl_context.hpp"
#include "wayland_egl_window.hpp"
#include "egl_mesh.hpp"
#include "egl_shader.hpp"

#include <wayland-client.h>

namespace renderer {

class EGLRenderer : public IRenderer {
private:
    std::unique_ptr<WaylandEGLContext>  context_;
    std::unique_ptr<WaylandEGLWindow>   window_;

    wl_display* wl_display_;
    wl_surface* wl_surface_;

    bool initialized_;
    int viewport_width_;
    int viewport_height_;

    float clear_r_, clear_g_, clear_b_, clear_a_;

    // Mesh and shader management
    std::unordered_map<const Mesh*, std::unique_ptr<EGLMesh>> mesh_cache_;
    std::unique_ptr<EGLShader> default_shader_;

public:
    EGLRenderer();
    ~EGLRenderer() override;

    bool initialize(wl_display* wl_display);
    void cleanup() override;

    void begin_frame() override;
    void end_frame() override;

    void render() override;

    RendererType get_type() const override { return RendererType::OPENGL_EGL; }
    bool is_initialized() const override { return initialized_; }

    void set_viewport(int width, int height) override;
    void clear_color(float r, float g, float b, float a) override;

    void draw_mesh(const Mesh& mesh, Shader* shader = nullptr) override;

    bool create_window(wl_surface *surface, int width, int height);
    void resize_window(int width, int height);

    Shader* get_default_shader() { return default_shader_.get(); }

private:
    void create_default_shader();
    EGLMesh* get_or_create_mesh(const Mesh& mesh);
};

}

#endif // EGL_RENDERER_HPP