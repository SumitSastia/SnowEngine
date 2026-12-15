#pragma once

#include <string>

#include "SnowEngine/core/context.h"
#include "SnowEngine/ecs/world.h"

class Scene {

public:

    std::string scene_name = "";

    const World& getWorld() const { return world; }

    virtual bool initialize(EngineContext* context) = 0;

    virtual void onEnter() = 0;
    virtual void onExit()  = 0;

    virtual void update(const float deltaTime) = 0;
    virtual void render() = 0;

protected:

    Scene() = default;
    World world;
};