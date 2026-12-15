#include "engine.h"
#include "input.h"

#include "utils/logger.h"
#include "scene/scene1.h"

#include "SnowEngine/resources/color.h"

SnowEngine::SnowEngine() {

    is_running = true;
    
    if (!Input::init(window)) {
        Logger::abort("FAILED TO INITIALIZE INPUT-SYSTEM!");
    }
}

bool SnowEngine::init() {

    static EngineContext mainContext {

        renderer,
        resourceManager
    };

    if (!sceneManager.init(&mainContext)) {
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

    frameBuffer.bind();
    renderer.clear(colors::BLACK);

    sceneManager.render();

    // Final Render
    renderer.bindDefaultFrameBuffer();
    renderer.clear();
    
    frameBuffer.bindColorTexture(0);
    renderFrame(0);

    this->renderText(
        "SNOW ENGINE",
        "Lato-Bold",
        colors::WHITE,
        glm::vec2(10.0f, 680.0f), 
        0.3f
    );

    renderer.endFrame(window);
}

void SnowEngine::renderFrame(const GLuint textureUnit) {

    renderer.toggleDepthTest(false);

    const Shader& shader = resourceManager.shaderManager.get("frame_default");
    // const Shader& shader = resourceManager.shaderManager.get("frame_depth");

    shader.use();
    shader.setInt("screen", textureUnit);

    gfx::renderScreenQuad();

    renderer.resetDepth();
}

void SnowEngine::terminate() {

    sceneManager.destroy();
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