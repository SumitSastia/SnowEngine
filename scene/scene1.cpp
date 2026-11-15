#include "scene1.h"
#include "utils/logger.h"

#include "SnowEngine/ecs/components/meshComponent.h"
#include "SnowEngine/ecs/components/transformComponent.h"

struct Camera {
    int data;
};

bool Scene1::initialize() {

    Entity player = world.createEntity();

    world.addComponent<TransformComponent>(player);
    // world.addComponent<TransformComponent>(player);

    world.removeComponent<MeshComponent>(player);

    return true;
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