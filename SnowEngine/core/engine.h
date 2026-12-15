#pragma once

#include "SnowEngine/core/window.h"
#include "SnowEngine/core/timer.h"
#include "SnowEngine/core/camera.h"

#include "SnowEngine/renderer/renderer.h"
#include "SnowEngine/renderer/text.h"
#include "SnowEngine/renderer/frames/frameBuffer.h"

#include "SnowEngine/resources/resource.h"

#include "SnowEngine/scene/sceneManager.h"

#include "SnowEngine/renderer/buffers/cameraBuffer.h"

class SnowEngine {

public:

    SnowEngine();

    bool init();
    void update(const float dt);
    void render();
    void terminate();

    void renderFrame(const GLuint textureUnit);

    void stop() { is_running = false; }
    bool isRunning() const { return is_running; }

    Window&   getWindow()   { return window; }
    Renderer& getRenderer() { return renderer; }

    MeshManager&   meshManager()   { return resourceManager.meshManager; }
    ShaderManager& shaderManager() { return resourceManager.shaderManager; }

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~//

    void renderText(
        std::string text,
        std::string font,
        glm::vec3   color,
        glm::vec2   pos,
        float       scale
    );

private:

    Window window;
    Renderer renderer;
    
    Timer globalTimer;
    Camera mainCamera;

    CameraUBO cameraUBO;

    ResourceManager resourceManager;
    SceneManager sceneManager;
    TextManager textManager;

    DefaultFrameBuffer frameBuffer;

    bool is_running;
};