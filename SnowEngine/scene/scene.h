#pragma once

#include <string>

class Scene {

public:

    std::string scene_name = "";

    virtual bool initialize() = 0;

    virtual void onEnter() = 0;
    virtual void onExit()  = 0;

    virtual void update(const float deltaTime) = 0;
    virtual void render() = 0;

protected:

    Scene() = default;
};