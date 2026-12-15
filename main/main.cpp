#include <iostream>

#include "utils/logger.h"
#include "SnowEngine/core/engine.h"

#define TESTING 0

int main() {

    SnowEngine engine;
    engine.init();

    float lastTime  = 0.0f;
    float deltaTime = 0.0f;

    if (!Logger::initialize()) {

        std::cerr << "FAILED TO INITIALIZE LOGGER!\n";
        std::abort();
    }

    while (engine.isRunning()) {

        // Time
        const float currentTime = static_cast<float>(glfwGetTime());

        deltaTime = currentTime - lastTime;
        lastTime  = currentTime;

        // Inputs & Update
        engine.update(deltaTime);

        // Render
        engine.render();

        if (TESTING) engine.stop();
    }

    engine.terminate();
    Logger::shutdown();

    std::cout << "Exited Successfully!\n";

    return 0;
}