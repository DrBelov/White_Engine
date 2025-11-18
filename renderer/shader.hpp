#ifndef SHADER_HPP
#define SHADER_HPP

#include <string>

namespace renderer {

class Shader {
public:
    virtual ~Shader() = default;

    virtual bool compile(const std::string& vertex_source, const std::string& fragment_source) = 0;
    virtual void bind() = 0;
    virtual void unbind() = 0;

    virtual void set_uniform_float(const std::string& name, float value) = 0;
    virtual void set_uniform_int(const std::string& name, int value) = 0;
    virtual void set_uniform_vec2(const std::string& name, float x, float y) = 0;
    virtual void set_uniform_vec3(const std::string& name, float x, float y, float z) = 0;
    virtual void set_uniform_vec4(const std::string& name, float x, float y, float z, float w) = 0;
    virtual void set_uniform_mat4(const std::string& name, const float* matrix) = 0;

    virtual bool is_compiled() const = 0;
};

}

#endif // SHADER_HPP
