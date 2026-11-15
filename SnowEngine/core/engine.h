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

    void stop() { is_running = false; }
    bool isRunning() const { return is_running; }

    Window&   getWindow()   { return window; }
    Renderer& getRenderer() { return renderer; }

private:

    Window   window;
    Renderer renderer;

    Timer globalTimer;

    bool is_running;
};