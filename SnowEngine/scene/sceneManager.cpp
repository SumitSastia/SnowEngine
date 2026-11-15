#include "sceneManager.h"

#include "utils/logger.h"

void SceneManager::destroy() {
    
    if (currentScene) currentScene->onExit();

    delete currentScene;
    currentScene = nullptr;
}

void SceneManager::setScene(Scene* nextScene) {

    if (currentScene) {
        currentScene->onExit();
    }

    delete currentScene;

    if (nextScene) {

        currentScene = nextScene;
        currentScene->initialize();
        currentScene->onEnter();
    }
    else {
        Logger::warn("'nextScene' parameter maybe [nullptr]");
        Logger::error("Uninitalized nextScene in SceneManager!");
    }
}

void SceneManager::update(const float deltaTime) {

    if (currentScene) {
        currentScene->update(deltaTime);
    }
}

void SceneManager::render() {

    if (currentScene) {
        currentScene->render();
    }
}
