#include "sceneManager.h"

#include "utils/logger.h"

bool SceneManager::init(ResourceManager* resourceManager) {

    currentScene = nullptr;
    nextScene = nullptr;

    resourceContext = resourceManager;

    return true;
}

void SceneManager::allocateScene(Scene* next) {

    if (nextScene) {
        startNextScene();
    }

    if (!next) {

        Logger::warn("'nextScene' parameter maybe [nullptr]");
        Logger::abort("Allocation of undefined nextScene!");
    }

    nextScene = next;
    nextScene->initialize(*resourceContext);
}

void SceneManager::startNextScene() {

    if (currentScene) {
        currentScene->onExit();
    }

    delete currentScene;

    if (nextScene) {

        currentScene = nextScene;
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
        currentScene->render(*resourceContext);
    }
}

void SceneManager::destroy() {
    
    if (currentScene) currentScene->onExit();

    delete currentScene;
    currentScene = nullptr;
}