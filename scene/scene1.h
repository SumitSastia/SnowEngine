#pragma once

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

    Entity box;
    Entity box2;

    Entity floor;
    Entity wall;

    Entity light;
};