#include "engine.h"
#include "input.h"

#include "utils/logger.h"
#include "scene/scene1.h"

SnowEngine::SnowEngine() {
    
    is_running = true;
}

bool SnowEngine::init() {

    if (!Logger::initialize()) {

        std::cerr << "FAILED TO INITIALIZE LOGGER!\n";
        std::abort();
    }

    if (!window.init()) {
        Logger::abort("FAILED TO INITIALIZE WINDOW!");
    }
    
    if (!renderer.init()) {
        Logger::abort("FAILED TO INITIALIZE RENDERER!");
    }
    
    if (!Input::init(window.getWindow())) {
        Logger::abort("FAILED TO INITIALIZE INPUT-SYSTEM!");
    }
    
    // if (!ShaderManager::initShaders()) {
        
    //     Logger::abort("FAILED TO INITIALIZE SHADER-MANAGER!");
    //     return false;
    // }

    if (!textManager.init()) {
        Logger::abort("FAILED TO INITIALIZE TEXT-MANAGER!");
    }

    // if (!meshManager.initialize()) {

    //     Logger::abort("FAILED TO INITIALIZE MESH-MANAGER!");
    //     return false;
    // }

    if (!resourceManager.initialize()) {
        Logger::abort("FAILED TO INITIALIZE RESOURCE-MANAGER!");
    }

    if (!sceneManager.init(&resourceManager)) {
        Logger::abort("FAILED TO INITIALIZE SCENE-MANAGER!");
    }
    
    window.toggleVsync(true);

    Camera::setActive(&mainCamera);
    cameraUBO.init();

    sceneManager.allocateScene(new Scene1());
    sceneManager.startNextScene();
        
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

    Camera::update(dt);
    cameraUBO.update();

    sceneManager.update(dt);
}

void SnowEngine::render() {

    const Shader& shader = resourceManager.shaderManager.get("test3D");

    shader.use();
    shader.setMat4("projection", Camera::getProjection());
    shader.setMat4("view", Camera::getView());
    shader.setMat4("model", glm::mat4(1.0f));

    sceneManager.render();
}

void SnowEngine::terminate() {

    sceneManager.destroy();
    resourceManager.destroy();
    textManager.destroy();

    Logger::shutdown();

    window.terminate();
    renderer.terminate();
}

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ //

void SnowEngine::renderText(
    std::string text,
    std::string font,
    glm::vec3   color,
    glm::vec2   pos,
    float       scale
) {
    renderer.toggleBlending(true);

    const Shader& shader = shaderManager().get("text");

    shader.use();
    shader.setVec3("textColor", color);

    textManager.renderText(
        text,
        font,
        pos,
        scale
    );

    renderer.resetBlending();
}