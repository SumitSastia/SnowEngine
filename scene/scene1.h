#pragma once

#include "SnowEngine/ecs/world.h"
#include "SnowEngine/scene/scene.h"

#include "SnowEngine/core/context.h"

class Scene1 : public Scene {

public:

    bool initialize(EngineContext* context) override;

    void onEnter() override;
    void onExit() override;

    void update(const float deltaTime) override;
    void render() override;

private:

    EngineContext* context;

    World world;
    Entity box;
};