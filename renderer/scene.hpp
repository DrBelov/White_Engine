#ifndef SCENE_HPP
#define SCENE_HPP

namespace renderer {

class IRenderer;

class IScene {
public:
    virtual ~IScene() = default;

    virtual void initialize() = 0;
    virtual void update(float delta_time) = 0;
    virtual void render(IRenderer& renderer) = 0;
    virtual void cleanup() = 0;
};

}

#endif // SCENE_HPP
