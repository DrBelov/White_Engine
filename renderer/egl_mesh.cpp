#include "egl_mesh.hpp"
#include <iostream>

using namespace renderer;

EGLMesh::EGLMesh()
    : vao_(0)
    , vbo_(0)
    , ebo_(0)
    , mesh_(nullptr)
    , uploaded_(false) {
}

EGLMesh::~EGLMesh() {
    cleanup();
}

EGLMesh::EGLMesh(EGLMesh&& other) noexcept
    : vao_(other.vao_)
    , vbo_(other.vbo_)
    , ebo_(other.ebo_)
    , mesh_(other.mesh_)
    , uploaded_(other.uploaded_) {
    other.vao_ = 0;
    other.vbo_ = 0;
    other.ebo_ = 0;
    other.mesh_ = nullptr;
    other.uploaded_ = false;
}

EGLMesh& EGLMesh::operator=(EGLMesh&& other) noexcept {
    if (this != &other) {
        cleanup();

        vao_ = other.vao_;
        vbo_ = other.vbo_;
        ebo_ = other.ebo_;
        mesh_ = other.mesh_;
        uploaded_ = other.uploaded_;

        other.vao_ = 0;
        other.vbo_ = 0;
        other.ebo_ = 0;
        other.mesh_ = nullptr;
        other.uploaded_ = false;
    }
    return *this;
}

void EGLMesh::cleanup() {
    if (ebo_ != 0) {
        glDeleteBuffers(1, &ebo_);
        ebo_ = 0;
    }
    if (vbo_ != 0) {
        glDeleteBuffers(1, &vbo_);
        vbo_ = 0;
    }
    if (vao_ != 0) {
        glDeleteVertexArrays(1, &vao_);
        vao_ = 0;
    }
    uploaded_ = false;
    mesh_ = nullptr;
}

void EGLMesh::upload(const Mesh& mesh) {
    cleanup();

    mesh_ = &mesh;

    if (mesh.vertex_count() == 0) {
        std::cerr << "EGLMesh: Cannot upload empty mesh" << std::endl;
        return;
    }

    // Generate and bind VAO
    glGenVertexArrays(1, &vao_);
    glBindVertexArray(vao_);

    // Generate and bind VBO
    glGenBuffers(1, &vbo_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER,
                 mesh.vertex_count() * sizeof(Vertex),
                 mesh.vertices().data(),
                 GL_STATIC_DRAW);

    // Set vertex attribute pointers
    // Position attribute (location 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                         (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);

    // Color attribute (location 1)
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                         (void*)offsetof(Vertex, color));
    glEnableVertexAttribArray(1);

    // Texture coordinate attribute (location 2)
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                         (void*)offsetof(Vertex, tex_coord));
    glEnableVertexAttribArray(2);

    // Normal attribute (location 3)
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                         (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(3);

    // If mesh has indices, create EBO
    if (mesh.has_indices()) {
        glGenBuffers(1, &ebo_);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                     mesh.index_count() * sizeof(uint32_t),
                     mesh.indices().data(),
                     GL_STATIC_DRAW);
    }

    // Unbind VAO (not VBO/EBO, they're stored in VAO state)
    glBindVertexArray(0);

    uploaded_ = true;
}

void EGLMesh::bind() {
    if (uploaded_) {
        glBindVertexArray(vao_);
    }
}

void EGLMesh::unbind() {
    glBindVertexArray(0);
}

void EGLMesh::draw() {
    if (!uploaded_ || !mesh_) {
        return;
    }

    bind();

    GLenum gl_primitive;
    switch (mesh_->primitive_type()) {
        case PrimitiveType::TRIANGLES:
            gl_primitive = GL_TRIANGLES;
            break;
        case PrimitiveType::TRIANGLE_STRIP:
            gl_primitive = GL_TRIANGLE_STRIP;
            break;
        case PrimitiveType::TRIANGLE_FAN:
            gl_primitive = GL_TRIANGLE_FAN;
            break;
        case PrimitiveType::LINES:
            gl_primitive = GL_LINES;
            break;
        case PrimitiveType::LINE_STRIP:
            gl_primitive = GL_LINE_STRIP;
            break;
        case PrimitiveType::POINTS:
            gl_primitive = GL_POINTS;
            break;
        default:
            gl_primitive = GL_TRIANGLES;
            break;
    }

    if (mesh_->has_indices()) {
        glDrawElements(gl_primitive, mesh_->index_count(), GL_UNSIGNED_INT, 0);
    } else {
        glDrawArrays(gl_primitive, 0, mesh_->vertex_count());
    }

    unbind();
}
