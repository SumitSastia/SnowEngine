#include "sceneManager.h"

#include "utils/logger.h"

#include "SnowEngine/ecs/systems/updatePointLights.h"

bool SceneManager::init(EngineContext* context) {

    currentScene = nullptr;
    nextScene = nullptr;

    this->context = context;

    pointLightUBO.init();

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
    nextScene->initialize(context);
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
        updatePointLights(currentScene->getWorld(), pointLightUBO);
    }
}

void SceneManager::render() {

    if (currentScene) {
        currentScene->render();
    }
}

void SceneManager::destroy() {
    
    if (currentScene) currentScene->onExit();

    delete currentScene;
    currentScene = nullptr;
}