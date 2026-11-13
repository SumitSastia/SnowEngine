#pragma once

#include "scene.h"

class SceneManager {

public:

    SceneManager();
    ~SceneManager();

    void setScene(Scene* nextScene);

    void update(const float deltaTime);
    void render();

    Scene* current() const { return currentScene; }

private:

    Scene* currentScene;

};