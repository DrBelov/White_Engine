#ifndef MESH_HPP
#define MESH_HPP

#include <vector>
#include <cstdint>

namespace renderer {

enum class PrimitiveType {
    TRIANGLES,
    TRIANGLE_STRIP,
    TRIANGLE_FAN,
    LINES,
    LINE_STRIP,
    POINTS
};

struct Vertex {
    float position[3];
    float color[4];
    float tex_coord[2];
    float normal[3];

    Vertex()
        : position{0.0f, 0.0f, 0.0f}
        , color{1.0f, 1.0f, 1.0f, 1.0f}
        , tex_coord{0.0f, 0.0f}
        , normal{0.0f, 0.0f, 1.0f} {}

    Vertex(float x, float y, float z)
        : position{x, y, z}
        , color{1.0f, 1.0f, 1.0f, 1.0f}
        , tex_coord{0.0f, 0.0f}
        , normal{0.0f, 0.0f, 1.0f} {}
};

class Mesh {
private:
    std::vector<Vertex> vertices_;
    std::vector<uint32_t> indices_;
    PrimitiveType primitive_type_;

public:
    Mesh(PrimitiveType type = PrimitiveType::TRIANGLES)
        : primitive_type_(type) {}

    void add_vertex(const Vertex& vertex) {
        vertices_.push_back(vertex);
    }

    void set_vertices(const std::vector<Vertex>& vertices) {
        vertices_ = vertices;
    }

    void set_indices(const std::vector<uint32_t>& indices) {
        indices_ = indices;
    }

    const std::vector<Vertex>& vertices() const { return vertices_; }
    const std::vector<uint32_t>& indices() const { return indices_; }
    PrimitiveType primitive_type() const { return primitive_type_; }

    bool has_indices() const { return !indices_.empty(); }
    size_t vertex_count() const { return vertices_.size(); }
    size_t index_count() const { return indices_.size(); }

    void clear() {
        vertices_.clear();
        indices_.clear();
    }
};

}

#endif // MESH_HPP
