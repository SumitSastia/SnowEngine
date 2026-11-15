#pragma once

#include "scene.h"

class SceneManager {

public:

    SceneManager():
        currentScene(nullptr) {
    }

    void setScene(Scene* nextScene);

    void update(const float deltaTime);
    void render();
    void destroy();

    Scene* current() const { return currentScene; }

private:

    Scene* currentScene;

};