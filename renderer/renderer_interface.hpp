#ifndef RENDERER_INTERFACE_HPP
#define RENDERER_INTERFACE_HPP

#include <cstdint>

namespace renderer {

class Mesh;
class Shader;

enum class RendererType {
    OPENGL_EGL,
    VULKAN,
    MOCK,
    NONE
};

struct RenderTarget {
    uint32_t* pixel_data;
    int width;
    int height;
    int stride;
};

struct WindowTarget {
    void* native_window;
    int width;
    int height;
};

class IRenderer {
public:
    virtual ~IRenderer() = default;

    virtual void cleanup() = 0;

    virtual void begin_frame() = 0;
    virtual void end_frame() = 0;

    virtual void render() = 0;

    virtual RendererType get_type() const = 0;
    virtual bool is_initialized() const = 0;

    virtual void set_viewport(int width, int height) = 0;
    virtual void clear_color(float r, float g, float b, float a) = 0;

    // New methods for mesh rendering
    virtual void draw_mesh(const Mesh& mesh, Shader* shader = nullptr) = 0;
};

}

#endif // RENDERER_INTERFACE_HPP