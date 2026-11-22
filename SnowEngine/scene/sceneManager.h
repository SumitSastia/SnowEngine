#pragma once

#include "scene.h"

class SceneManager {

public:

    bool init(ResourceManager* resourceManager);

    void allocateScene(Scene* next);
    void startNextScene();

    void update(const float deltaTime);
    void render();
    void destroy();

    Scene* current() const { return currentScene; }

private:

    Scene* currentScene;
    Scene* nextScene;

    ResourceManager* resourceContext;
};