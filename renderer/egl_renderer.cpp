#include "egl_renderer.hpp"
#include "mesh.hpp"
#include <iostream>
#include <cstring>

#include "test_scenes.hpp"

using namespace renderer;

static QuadScene triangle_scene{};

EGLRenderer::EGLRenderer()
    : context_(std::make_unique<WaylandEGLContext>())
    , window_(std::make_unique<WaylandEGLWindow>())
    , wl_display_(nullptr)
    , wl_surface_(nullptr)
    , initialized_(false)
    , viewport_width_(1920)
    , viewport_height_(1080)
    , clear_r_(0.4f)
    , clear_g_(0.6f)
    , clear_b_(0.8f)
    , clear_a_(1.0f) {
}

EGLRenderer::~EGLRenderer() {
    cleanup();
}

bool EGLRenderer::initialize(wl_display* wl_display) {
    if (initialized_) {
        return true;
    }

    if (!wl_display) {
        std::cerr << "EGLRenderer: Wayland display is null" << std::endl;
        return false;
    }

    wl_display_ = wl_display;

    if (!context_->initialize(wl_display_)) {
        std::cerr << "EGLRenderer: Failed to initialize EGL context" << std::endl;
        return false;
    }

    // Initialize GLAD after making EGL context current
    if (!context_->make_current(EGL_NO_SURFACE)) {
        std::cerr << "EGLRenderer: Failed to make EGL context current for GLAD initialization" << std::endl;
        return false;
    }

    int glad_version = gladLoadGLES2((GLADloadfunc)eglGetProcAddress);
    if (glad_version == 0) {
        std::cerr << "EGLRenderer: Failed to initialize GLAD" << std::endl;
        return false;
    }

    std::cout << "GLAD initialized with OpenGL ES "
              << GLAD_VERSION_MAJOR(glad_version) << "."
              << GLAD_VERSION_MINOR(glad_version) << std::endl;

    create_default_shader();

    initialized_ = true;

    triangle_scene.initialize();

    return true;
}

void EGLRenderer::cleanup() {
    mesh_cache_.clear();
    default_shader_.reset();

    if (context_) {
        context_->cleanup();
    }

    initialized_ = false;
}

void EGLRenderer::begin_frame() {
    if (!initialized_) {
        return;
    }

    if (!context_->make_current(window_->get_surface())) {
        std::cerr << "EGLRenderer: Failed to make EGL context current" << std::endl;
        return;
    }

    glViewport(0, 0, viewport_width_, viewport_height_);
    glClearColor(clear_r_, clear_g_, clear_b_, clear_a_);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void EGLRenderer::end_frame() {
    if (!initialized_) {
        return;
    }

    if (window_->get_surface()) {
        context_->swap_buffers(window_->get_surface());
    }
}

void EGLRenderer::render() {
    if (!initialized_ || !window_->is_valid()) {
        return;
    }

    begin_frame();
    triangle_scene.update(0.01);
    triangle_scene.render(*this);
    end_frame();
}

void EGLRenderer::set_viewport(int width, int height) {
    viewport_width_ = width;
    viewport_height_ = height;
}

void EGLRenderer::clear_color(float r, float g, float b, float a) {
    clear_r_ = r;
    clear_g_ = g;
    clear_b_ = b;
    clear_a_ = a;
}

bool EGLRenderer::create_window(wl_surface *surface, int width, int height) {
    wl_surface_ = surface;

    if(!window_->create(surface, context_->get_display(), context_->get_config(), width, height)) {
        return false;
    }

    if(!context_->make_current(window_->get_surface())) {
        return false;
    }

    return true;
}

void EGLRenderer::resize_window(int width, int height) {
    window_->resize(width, height);
}

void EGLRenderer::draw_mesh(const Mesh& mesh, Shader* shader) {
    if (!initialized_) {
        return;
    }

    // Get or create EGLMesh for this Mesh
    EGLMesh* egl_mesh = get_or_create_mesh(mesh);
    if (!egl_mesh || !egl_mesh->is_uploaded()) {
        std::cerr << "EGLRenderer: Failed to get or create mesh" << std::endl;
        return;
    }

    // Use provided shader or default shader
    Shader* active_shader = shader ? shader : default_shader_.get();
    if (!active_shader || !active_shader->is_compiled()) {
        std::cerr << "EGLRenderer: No valid shader available" << std::endl;
        return;
    }

    // Bind shader and draw mesh
    active_shader->bind();
    egl_mesh->draw();
    active_shader->unbind();
}

void EGLRenderer::create_default_shader() {
    default_shader_ = std::make_unique<EGLShader>();

    // Default vertex shader - supports position and color attributes
    const std::string vertex_source = R"(
        #version 320 es
        precision mediump float;
        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec4 aColor;
        out vec4 vertexColor;
        void main() {
            gl_Position = vec4(aPos, 1.0);
            vertexColor = aColor;
        }
    )";

    // Default fragment shader - uses vertex color
    const std::string fragment_source = R"(
        #version 320 es
        precision mediump float;
        in vec4 vertexColor;
        out vec4 FragColor;
        void main() {
            FragColor = vertexColor;
        }
    )";

    if (!default_shader_->compile(vertex_source, fragment_source)) {
        std::cerr << "EGLRenderer: Failed to compile default shader" << std::endl;
        default_shader_.reset();
    }
}

EGLMesh* EGLRenderer::get_or_create_mesh(const Mesh& mesh) {
    const Mesh* mesh_ptr = &mesh;

    // Check if mesh is already cached
    auto it = mesh_cache_.find(mesh_ptr);
    if (it != mesh_cache_.end()) {
        return it->second.get();
    }

    // Create new EGLMesh and upload data
    auto egl_mesh = std::make_unique<EGLMesh>();
    egl_mesh->upload(mesh);

    EGLMesh* result = egl_mesh.get();
    mesh_cache_[mesh_ptr] = std::move(egl_mesh);

    return result;
}