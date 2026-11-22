#pragma once

#include <string>

#include "SnowEngine/resources/resource.h"

class Scene {

public:

    std::string scene_name = "";

    virtual bool initialize(ResourceManager& resourceManager) = 0;

    virtual void onEnter() = 0;
    virtual void onExit()  = 0;

    virtual void update(const float deltaTime) = 0;
    virtual void render(ResourceManager& resourceManager) = 0;

protected:

    Scene() = default;
};