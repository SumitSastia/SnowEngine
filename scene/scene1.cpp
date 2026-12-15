#include "scene1.h"
#include "utils/logger.h"

#include "SnowEngine/ecs/components/mesh.h"
#include "SnowEngine/ecs/components/transform.h"
#include "SnowEngine/ecs/components/material.h"
#include "SnowEngine/ecs/components/pointLight.h"

#include "SnowEngine/ecs/systems/renderSystem.h"
#include "SnowEngine/ecs/systems/computeModel.h"
#include "SnowEngine/ecs/systems/computeShader.h"

bool Scene1::initialize(EngineContext* context) {

    this->context = context;

    box   = world.createEntity();
    box2  = world.createEntity();
    light = world.createEntity();

    {
        Transform& transform = world.addComponent<Transform>(box);
        Mesh&      mesh      = world.addComponent<Mesh>(box);
        Material&  material  = world.addComponent<Material>(box);

        mesh.meshIDs.push_back(
            context->resourceManager.meshManager.getCube()
        );

        MaterialData rawMaterial {};

        rawMaterial.shaderID = context->resourceManager.shaderManager.getHandle("phong3D");
        rawMaterial.albedo   = context->resourceManager.textureManager.load("assets/textures/wood_box.png");

        material.materialID = context->resourceManager.materialManager.loadMaterial(rawMaterial);
    }

    {
        Transform& transform = world.addComponent<Transform>(box2);
        Mesh&      mesh      = world.addComponent<Mesh>(box2);
        Material&  material  = world.addComponent<Material>(box2);

        transform.position = glm::vec3(-1.0f, 0.5f, 2.0f);

        mesh.meshIDs.push_back(
            context->resourceManager.meshManager.getCubeNorm()
        );

        MaterialData rawMaterial {};

        // rawMaterial.shaderID  = context->resourceManager.shaderManager.getHandle("pbr3D");
        rawMaterial.albedo    = context->resourceManager.textureManager.load("assets/pbr-textures/MetalCrateAlbedo.png");
        rawMaterial.normal    = context->resourceManager.textureManager.load("assets/pbr-textures/MetalCrateNormal.png", true);
        rawMaterial.height    = context->resourceManager.textureManager.load("assets/pbr-textures/MetalCrateHeightMap.png", true);
        rawMaterial.metallic  = context->resourceManager.textureManager.load("assets/pbr-textures/MetalCrateMetallic.png");
        rawMaterial.roughness = context->resourceManager.textureManager.load("assets/pbr-textures/MetalCrateRoughness.png");        

        material.materialID = processMaterial(rawMaterial, context->resourceManager);
    }

    {
        Transform&  transform = world.addComponent<Transform>(light);
        Mesh&       mesh      = world.addComponent<Mesh>(light);
        Material&   material  = world.addComponent<Material>(light);
        PointLight& plight    = world.addComponent<PointLight>(light);

        transform.position = glm::vec3(2.0f);
        transform.scale = glm::vec3(0.5f);

        plight.color = colors::YELLOW;
        
        plight.constant = 1.0f;
        plight.linear = 0.001f;
        plight.quadratic = 0.016f;

        mesh.meshIDs.push_back(
            context->resourceManager.meshManager.getCube()
        );

        MaterialData rawMaterial {};

        rawMaterial.shaderID = context->resourceManager.shaderManager.getHandle("light3D");
        rawMaterial.baseColor = plight.color;

        material.materialID = context->resourceManager.materialManager.loadMaterial(rawMaterial);
    }

    return true;
}

void Scene1::onEnter() {
    Logger::info("Scene1 initialized!");
}

void Scene1::onExit() {
    Logger::info("Scene1 completed!");
}

void Scene1::update(const float deltaTime) {

    computeAllTransforms(world);
}

void Scene1::render() {

    renderMesh(*context, world);
    renderLight(*context, world);
}