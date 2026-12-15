#pragma once

#include "scene.h"
#include "SnowEngine/core/context.h"

#include "SnowEngine/renderer/buffers/pointLightBuffer.h"

class SceneManager {

public:

    bool init(EngineContext* context);

    void allocateScene(Scene* next);
    void startNextScene();

    void update(const float deltaTime);
    void render();
    void destroy();

    Scene* current() const { return currentScene; }

private:

    EngineContext* context;

    Scene* currentScene;
    Scene* nextScene;

    PointLightUBO pointLightUBO;
};