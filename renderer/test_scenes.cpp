#include "test_scenes.hpp"
#include "renderer_interface.hpp"
#include "egl_shader.hpp"
#include "egl_renderer.hpp"
#include <cmath>

using namespace renderer;

// ============================================================================
// TriangleScene - Basic static triangle
// ============================================================================

TriangleScene::TriangleScene()
    : initialized_(false) {
}

void TriangleScene::initialize() {
    if (initialized_) {
        return;
    }

    // Create a simple triangle with colors
    Vertex v1(-0.5f, -0.5f, 0.0f);
    v1.color[0] = 1.0f; v1.color[1] = 0.0f; v1.color[2] = 0.0f; v1.color[3] = 1.0f; // Red

    Vertex v2(0.5f, -0.5f, 0.0f);
    v2.color[0] = 0.0f; v2.color[1] = 1.0f; v2.color[2] = 0.0f; v2.color[3] = 1.0f; // Green

    Vertex v3(0.0f, 0.5f, 0.0f);
    v3.color[0] = 0.0f; v3.color[1] = 0.0f; v3.color[2] = 1.0f; v3.color[3] = 1.0f; // Blue

    triangle_mesh_.add_vertex(v1);
    triangle_mesh_.add_vertex(v2);
    triangle_mesh_.add_vertex(v3);

    initialized_ = true;
}

void TriangleScene::update(float delta_time) {
    // Static triangle, no updates needed
}

void TriangleScene::render(IRenderer& renderer) {
    if (!initialized_) {
        initialize();
    }

    renderer.draw_mesh(triangle_mesh_);
}

void TriangleScene::cleanup() {
    triangle_mesh_.clear();
    initialized_ = false;
}

// ============================================================================
// AnimatedTriangleScene - Rotating triangle with custom shader
// ============================================================================

AnimatedTriangleScene::AnimatedTriangleScene()
    : initialized_(false)
    , rotation_angle_(0.0f)
    , rotation_speed_(1.0f) {
}

void AnimatedTriangleScene::initialize() {
    if (initialized_) {
        return;
    }

    // Create a triangle with uniform color (shader will handle rotation)
    Vertex v1(-0.5f, -0.5f, 0.0f);
    v1.color[0] = 1.0f; v1.color[1] = 0.5f; v1.color[2] = 0.2f; v1.color[3] = 1.0f; // Orange

    Vertex v2(0.5f, -0.5f, 0.0f);
    v2.color[0] = 1.0f; v2.color[1] = 0.5f; v2.color[2] = 0.2f; v2.color[3] = 1.0f;

    Vertex v3(0.0f, 0.5f, 0.0f);
    v3.color[0] = 1.0f; v3.color[1] = 0.5f; v3.color[2] = 0.2f; v3.color[3] = 1.0f;

    triangle_mesh_.add_vertex(v1);
    triangle_mesh_.add_vertex(v2);
    triangle_mesh_.add_vertex(v3);

    initialized_ = true;
}

void AnimatedTriangleScene::update(float delta_time) {
    rotation_angle_ += rotation_speed_ * delta_time;
    if (rotation_angle_ > 2.0f * M_PI) {
        rotation_angle_ -= 2.0f * M_PI;
    }
}

void AnimatedTriangleScene::create_rotation_shader(IRenderer& renderer) {
    // Try to cast to EGLRenderer to create EGLShader
    if (renderer.get_type() == RendererType::OPENGL_EGL) {
        rotation_shader_ = std::make_unique<EGLShader>();

        const std::string vertex_source = R"(
            #version 320 es
            precision mediump float;
            layout (location = 0) in vec3 aPos;
            layout (location = 1) in vec4 aColor;
            uniform float angle;
            out vec4 vertexColor;
            void main() {
                float s = sin(angle);
                float c = cos(angle);
                mat2 rot = mat2(c, -s, s, c);
                vec2 pos = rot * aPos.xy;
                gl_Position = vec4(pos, aPos.z, 1.0);
                vertexColor = aColor;
            }
        )";

        const std::string fragment_source = R"(
            #version 320 es
            precision mediump float;
            in vec4 vertexColor;
            out vec4 FragColor;
            void main() {
                FragColor = vertexColor;
            }
        )";

        rotation_shader_->compile(vertex_source, fragment_source);
    }
}

void AnimatedTriangleScene::render(IRenderer& renderer) {
    if (!initialized_) {
        initialize();
    }

    // Create shader if not already created
    if (!rotation_shader_) {
        create_rotation_shader(renderer);
    }

    // Set rotation uniform
    if (rotation_shader_ && rotation_shader_->is_compiled()) {
        rotation_shader_->bind();
        rotation_shader_->set_uniform_float("angle", rotation_angle_);
        renderer.draw_mesh(triangle_mesh_, rotation_shader_.get());
    } else {
        // Fallback to default shader
        renderer.draw_mesh(triangle_mesh_);
    }
}

void AnimatedTriangleScene::cleanup() {
    triangle_mesh_.clear();
    rotation_shader_.reset();
    initialized_ = false;
}

// ============================================================================
// QuadScene - Two triangles forming a colored quad
// ============================================================================

QuadScene::QuadScene()
    : initialized_(false) {
}

void QuadScene::initialize() {
    if (initialized_) {
        return;
    }

    // Create a quad using indexed triangles
    Vertex v1(-0.5f, -0.5f, 0.0f);  // Bottom-left
    v1.color[0] = 1.0f; v1.color[1] = 0.0f; v1.color[2] = 0.0f; v1.color[3] = 1.0f;

    Vertex v2(0.5f, -0.5f, 0.0f);   // Bottom-right
    v2.color[0] = 0.0f; v2.color[1] = 1.0f; v2.color[2] = 0.0f; v2.color[3] = 1.0f;

    Vertex v3(0.5f, 0.5f, 0.0f);    // Top-right
    v3.color[0] = 0.0f; v3.color[1] = 0.0f; v3.color[2] = 1.0f; v3.color[3] = 1.0f;

    Vertex v4(-0.5f, 0.5f, 0.0f);   // Top-left
    v4.color[0] = 1.0f; v4.color[1] = 1.0f; v4.color[2] = 0.0f; v4.color[3] = 1.0f;

    quad_mesh_.add_vertex(v1);
    quad_mesh_.add_vertex(v2);
    quad_mesh_.add_vertex(v3);
    quad_mesh_.add_vertex(v4);

    // Two triangles: 0-1-2 and 0-2-3
    std::vector<uint32_t> indices = {0, 1, 2, 0, 2, 3};
    quad_mesh_.set_indices(indices);

    initialized_ = true;
}

void QuadScene::update(float delta_time) {
    // Static quad, no updates needed
}

void QuadScene::render(IRenderer& renderer) {
    if (!initialized_) {
        initialize();
    }

    renderer.draw_mesh(quad_mesh_);
}

void QuadScene::cleanup() {
    quad_mesh_.clear();
    initialized_ = false;
}
