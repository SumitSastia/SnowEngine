#include "scene1.h"
#include "utils/logger.h"

#include "SnowEngine/ecs/components/meshComponent.h"
#include "SnowEngine/ecs/components/transformComponent.h"
#include "SnowEngine/ecs/components/materialComponent.h"

#include "SnowEngine/ecs/systems/renderSystem.h"

bool Scene1::initialize(EngineContext* context) {

    this->context = context;

    box = world.createEntity();

    TransformComponent& transform = world.addComponent<TransformComponent>(box);
    MeshComponent&      mesh      = world.addComponent<MeshComponent>(box);
    MaterialComponent&  material  = world.addComponent<MaterialComponent>(box);

    mesh.meshIDs.push_back(
        context->resourceManager.meshManager.getCube()
    );

    material.materialID = 0U; // DEFAULT TEST_MATERIAL_ID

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

    // const auto& mesh = world.getComponent<MeshComponent>(box);

    // for (const auto meshID: mesh.meshIDs) {
    //     resourceManager.meshManager.drawMesh(meshID);
    // }

    renderMesh(*context, world);
}