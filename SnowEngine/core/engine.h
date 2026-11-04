#pragma once

#include "SnowEngine/core/window.h"
#include "SnowEngine/core/timer.h"

#include "SnowEngine/renderer/renderer.h"

class SnowEngine {

public:

    SnowEngine();

    bool init();
    void update(const float dt);
    void terminate();

private:

    Window   window;
    Renderer renderer;

    Timer globalTimer;
};