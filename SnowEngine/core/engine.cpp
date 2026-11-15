#include "engine.h"
#include "input.h"

#include "SnowEngine/renderer/text.h"
#include "SnowEngine/renderer/shaderManager.h"

#include "utils/logger.h"

#include <glad/glad.h>

SnowEngine::SnowEngine() {
    
    is_running = true;
}

bool SnowEngine::init() {

    if (!Logger::initialize()) {

        std::cout << "FAILED TO INITIALIZE LOGGER!\n";
        return false;
    }

    if (!window.init()) {

        Logger::abort("FAILED TO INITIALIZE WINDOW!");
        return false;
    }
    
    if (!renderer.init()) {
        
        Logger::abort("FAILED TO INITIALIZE RENDERER!");
        return false;
    }
    
    if (!Input::init(window.getWindow())) {
        
        Logger::abort("FAILED TO INITIALIZE INPUT-SYSTEM!");
        return false;
    }
    
    if (!ShaderManager::initShaders()) {
        
        Logger::abort("FAILED TO INITIALIZE SHADER-MANAGER!");
        return false;
    }

    if (!TextManager::init()) {

        Logger::abort("FAILED TO INITIALIZE TEXT-MANAGER!");
        return false;
    }
    
    window.toggleVsync(true);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    return true;
}

void SnowEngine::update(const float dt) {

    Input::update();
    glfwPollEvents();

    if (
        Input::isKeyPressed(GLFW_KEY_ESCAPE) ||
        glfwWindowShouldClose(window.getWindow())
    ) {
        is_running = false;
    }
}

void SnowEngine::terminate() {

    Logger::shutdown();

    window.terminate();
    renderer.terminate();
}