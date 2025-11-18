#include "egl_shader.hpp"
#include <iostream>

using namespace renderer;

EGLShader::EGLShader()
    : program_(0)
    , vertex_shader_(0)
    , fragment_shader_(0)
    , compiled_(false) {
}

EGLShader::~EGLShader() {
    if (program_ != 0) {
        glDeleteProgram(program_);
    }
    if (vertex_shader_ != 0) {
        glDeleteShader(vertex_shader_);
    }
    if (fragment_shader_ != 0) {
        glDeleteShader(fragment_shader_);
    }
}

bool EGLShader::compile_shader(GLuint shader, const std::string& source) {
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLchar info_log[512];
        glGetShaderInfoLog(shader, 512, nullptr, info_log);
        std::cerr << "Shader compilation failed: " << info_log << std::endl;
        return false;
    }

    return true;
}

bool EGLShader::link_program() {
    glLinkProgram(program_);

    GLint success;
    glGetProgramiv(program_, GL_LINK_STATUS, &success);
    if (!success) {
        GLchar info_log[512];
        glGetProgramInfoLog(program_, 512, nullptr, info_log);
        std::cerr << "Shader program linking failed: " << info_log << std::endl;
        return false;
    }

    return true;
}

bool EGLShader::compile(const std::string& vertex_source, const std::string& fragment_source) {
    // Clean up previous shaders if they exist
    if (program_ != 0) {
        glDeleteProgram(program_);
        program_ = 0;
    }
    if (vertex_shader_ != 0) {
        glDeleteShader(vertex_shader_);
        vertex_shader_ = 0;
    }
    if (fragment_shader_ != 0) {
        glDeleteShader(fragment_shader_);
        fragment_shader_ = 0;
    }
    uniform_cache_.clear();
    compiled_ = false;

    // Create and compile vertex shader
    vertex_shader_ = glCreateShader(GL_VERTEX_SHADER);
    if (!compile_shader(vertex_shader_, vertex_source)) {
        return false;
    }

    // Create and compile fragment shader
    fragment_shader_ = glCreateShader(GL_FRAGMENT_SHADER);
    if (!compile_shader(fragment_shader_, fragment_source)) {
        return false;
    }

    // Create and link program
    program_ = glCreateProgram();
    glAttachShader(program_, vertex_shader_);
    glAttachShader(program_, fragment_shader_);

    if (!link_program()) {
        return false;
    }

    // Shaders are linked into program, can be deleted now
    glDeleteShader(vertex_shader_);
    glDeleteShader(fragment_shader_);
    vertex_shader_ = 0;
    fragment_shader_ = 0;

    compiled_ = true;
    return true;
}

void EGLShader::bind() {
    if (compiled_) {
        glUseProgram(program_);
    }
}

void EGLShader::unbind() {
    glUseProgram(0);
}

GLint EGLShader::get_uniform_location(const std::string& name) {
    auto it = uniform_cache_.find(name);
    if (it != uniform_cache_.end()) {
        return it->second;
    }

    GLint location = glGetUniformLocation(program_, name.c_str());
    uniform_cache_[name] = location;
    return location;
}

void EGLShader::set_uniform_float(const std::string& name, float value) {
    GLint location = get_uniform_location(name);
    if (location != -1) {
        glUniform1f(location, value);
    }
}

void EGLShader::set_uniform_int(const std::string& name, int value) {
    GLint location = get_uniform_location(name);
    if (location != -1) {
        glUniform1i(location, value);
    }
}

void EGLShader::set_uniform_vec2(const std::string& name, float x, float y) {
    GLint location = get_uniform_location(name);
    if (location != -1) {
        glUniform2f(location, x, y);
    }
}

void EGLShader::set_uniform_vec3(const std::string& name, float x, float y, float z) {
    GLint location = get_uniform_location(name);
    if (location != -1) {
        glUniform3f(location, x, y, z);
    }
}

void EGLShader::set_uniform_vec4(const std::string& name, float x, float y, float z, float w) {
    GLint location = get_uniform_location(name);
    if (location != -1) {
        glUniform4f(location, x, y, z, w);
    }
}

void EGLShader::set_uniform_mat4(const std::string& name, const float* matrix) {
    GLint location = get_uniform_location(name);
    if (location != -1) {
        glUniformMatrix4fv(location, 1, GL_FALSE, matrix);
    }
}
