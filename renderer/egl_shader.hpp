#ifndef EGL_SHADER_HPP
#define EGL_SHADER_HPP

#include "shader.hpp"
#include <glad/gles2.h>
#include <unordered_map>

namespace renderer {

class EGLShader : public Shader {
private:
    GLuint program_;
    GLuint vertex_shader_;
    GLuint fragment_shader_;
    bool compiled_;
    std::unordered_map<std::string, GLint> uniform_cache_;

    GLint get_uniform_location(const std::string& name);
    bool compile_shader(GLuint shader, const std::string& source);
    bool link_program();

public:
    EGLShader();
    ~EGLShader() override;

    bool compile(const std::string& vertex_source, const std::string& fragment_source) override;
    void bind() override;
    void unbind() override;

    void set_uniform_float(const std::string& name, float value) override;
    void set_uniform_int(const std::string& name, int value) override;
    void set_uniform_vec2(const std::string& name, float x, float y) override;
    void set_uniform_vec3(const std::string& name, float x, float y, float z) override;
    void set_uniform_vec4(const std::string& name, float x, float y, float z, float w) override;
    void set_uniform_mat4(const std::string& name, const float* matrix) override;

    bool is_compiled() const override { return compiled_; }
    GLuint get_program() const { return program_; }
};

}

#endif // EGL_SHADER_HPP
