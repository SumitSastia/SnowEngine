#pragma once

#include "SnowEngine/ecs/world.h"
#include "SnowEngine/scene/scene.h"

class Scene1 : public Scene {

public:

    bool initialize(ResourceManager& resourceManager) override;

    void onEnter() override;
    void onExit() override;

    void update(const float deltaTime) override;
    void render(ResourceManager& resourceManager) override;

private:

    World world;
    Entity box;

    // ResourceManager* resourceContext;
};