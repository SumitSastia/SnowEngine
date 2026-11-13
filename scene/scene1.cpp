#include "scene1.h"
#include "utils/logger.h"

#include "SnowEngine/core/timer.h"

Scene1::Scene1() {

}

void Scene1::onEnter() {
    Logger::info("Scene1 initialized!");
}

void Scene1::onExit() {
    Logger::info("Scene1 completed!");
}

void Scene1::update(const float deltaTime) {

    // Logger::info("Updating...");
}

void Scene1::render() {
    
    // Logger::info("Rendering...");
    // Time::delay(1.0f);
}