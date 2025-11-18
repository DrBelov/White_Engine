#ifndef TEST_SCENES_HPP
#define TEST_SCENES_HPP

#include "scene.hpp"
#include "mesh.hpp"
#include "shader.hpp"
#include <memory>

namespace renderer {

// Basic static triangle scene
class TriangleScene : public IScene {
private:
    Mesh triangle_mesh_;
    bool initialized_;

public:
    TriangleScene();
    ~TriangleScene() override = default;

    void initialize() override;
    void update(float delta_time) override;
    void render(IRenderer& renderer) override;
    void cleanup() override;
};

// Animated rotating triangle with custom shader
class AnimatedTriangleScene : public IScene {
private:
    Mesh triangle_mesh_;
    std::unique_ptr<Shader> rotation_shader_;
    bool initialized_;
    float rotation_angle_;

public:
    AnimatedTriangleScene();
    ~AnimatedTriangleScene() override = default;

    void initialize() override;
    void update(float delta_time) override;
    void render(IRenderer& renderer) override;
    void cleanup() override;

    void set_rotation_speed(float speed) { rotation_speed_ = speed; }

private:
    float rotation_speed_;
    void create_rotation_shader(IRenderer& renderer);
};

// Colored quad scene (two triangles)
class QuadScene : public IScene {
private:
    Mesh quad_mesh_;
    bool initialized_;

public:
    QuadScene();
    ~QuadScene() override = default;

    void initialize() override;
    void update(float delta_time) override;
    void render(IRenderer& renderer) override;
    void cleanup() override;
};

}

#endif // TEST_SCENES_HPP
