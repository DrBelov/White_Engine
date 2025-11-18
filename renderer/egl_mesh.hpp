#ifndef EGL_MESH_HPP
#define EGL_MESH_HPP

#include "mesh.hpp"
#include <glad/gles2.h>

namespace renderer {

class EGLMesh {
private:
    GLuint vao_;
    GLuint vbo_;
    GLuint ebo_;
    const Mesh* mesh_;
    bool uploaded_;

public:
    EGLMesh();
    ~EGLMesh();

    // Non-copyable
    EGLMesh(const EGLMesh&) = delete;
    EGLMesh& operator=(const EGLMesh&) = delete;

    // Movable
    EGLMesh(EGLMesh&& other) noexcept;
    EGLMesh& operator=(EGLMesh&& other) noexcept;

    void upload(const Mesh& mesh);
    void bind();
    void unbind();
    void draw();

    bool is_uploaded() const { return uploaded_; }
    const Mesh* get_mesh() const { return mesh_; }

private:
    void cleanup();
};

}

#endif // EGL_MESH_HPP
