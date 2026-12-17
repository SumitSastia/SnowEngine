#include "scene1.h"
#include "utils/logger.h"

#include "SnowEngine/core/input.h"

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
    floor = world.createEntity();
    wall  = world.createEntity();
    light = world.createEntity();

    {
        Transform& transform = world.addComponent<Transform>(box);
        Mesh&      mesh      = world.addComponent<Mesh>(box);
        Material&  material  = world.addComponent<Material>(box);

        mesh.meshIDs.push_back(
            context->resourceManager.meshManager.getCube()
        );

        MaterialData rawMaterial {};

        rawMaterial.albedo  = context->resourceManager.textureManager.load("assets/textures/wood_box.png", gfx::SRGBA);
        material = processMaterial(rawMaterial, context->resourceManager);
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

        rawMaterial.albedo    = context->resourceManager.textureManager.load("assets/pbr-textures/MetalCrate/MetalCrateAlbedo.png",    gfx::SRGBA);
        rawMaterial.normal    = context->resourceManager.textureManager.load("assets/pbr-textures/MetalCrate/MetalCrateNormal.png",    gfx::RGB);
        rawMaterial.height    = context->resourceManager.textureManager.load("assets/pbr-textures/MetalCrate/MetalCrateHeightMap.png", gfx::RED);
        rawMaterial.metallic  = context->resourceManager.textureManager.load("assets/pbr-textures/MetalCrate/MetalCrateMetallic.png",  gfx::RED);
        rawMaterial.roughness = context->resourceManager.textureManager.load("assets/pbr-textures/MetalCrate/MetalCrateRoughness.png", gfx::RED);     

        material = processMaterial(rawMaterial, context->resourceManager);
    }

    {
        Transform& transform = world.addComponent<Transform>(floor);
        Mesh&      mesh      = world.addComponent<Mesh>(floor);
        Material&  material  = world.addComponent<Material>(floor);

        transform.position = glm::vec3(0.0f, -1.5f, 0.0f);
        transform.rotation = glm::vec3(-90.0f, 0.0f, 0.0f);

        transform.scale = 5.0f * glm::vec3(1.0f);

        mesh.meshIDs.push_back(
            context->resourceManager.meshManager.getQuad()
        );

        MaterialData rawMaterial {};

        rawMaterial.albedo    = context->resourceManager.textureManager.load("assets/pbr-textures/FloorTiles/AlternatingHandmadeTilesAlbedo.png",    gfx::SRGBA);
        rawMaterial.normal    = context->resourceManager.textureManager.load("assets/pbr-textures/FloorTiles/AlternatingHandmadeTilesNormal.png",    gfx::RGB);
        rawMaterial.height    = context->resourceManager.textureManager.load("assets/pbr-textures/FloorTiles/AlternatingHandmadeTilesHeightMap.png", gfx::RED);
        rawMaterial.metallic  = context->resourceManager.textureManager.load("assets/pbr-textures/FloorTiles/AlternatingHandmadeTilesMetallic.png",  gfx::RED);
        rawMaterial.roughness = context->resourceManager.textureManager.load("assets/pbr-textures/FloorTiles/AlternatingHandmadeTilesRoughness.png", gfx::RED);  
        
        // rawMaterial.albedo = context->resourceManager.textureManager.load("assets/pbr-textures/Hikoni-Planks/hinoki_planks_diff.jpg", gfx::SRGBA);
        // rawMaterial.normal = context->resourceManager.textureManager.load("assets/pbr-textures/Hikoni-Planks/hinoki_planks_nor.jpg",  gfx::RGB);
        // rawMaterial.armMap = context->resourceManager.textureManager.load("assets/pbr-textures/Hikoni-Planks/hinoki_planks_arm.jpg",  gfx::RGB);

        // rawMaterial.albedo = context->resourceManager.textureManager.load("assets/pbr-textures/Cedar-Planks/japanese_cedar_planks_diff.jpg", gfx::SRGBA);
        // rawMaterial.normal = context->resourceManager.textureManager.load("assets/pbr-textures/Cedar-Planks/japanese_cedar_planks_nor.jpg",  gfx::RGB);
        // rawMaterial.armMap = context->resourceManager.textureManager.load("assets/pbr-textures/Cedar-Planks/japanese_cedar_planks_arm.jpg",  gfx::RGB);

        // rawMaterial.albedo = context->resourceManager.textureManager.load("assets/pbr-textures/Bamboo-Wall/bamboo_wall_03_diff.jpg", gfx::SRGBA);
        // rawMaterial.normal = context->resourceManager.textureManager.load("assets/pbr-textures/Bamboo-Wall/bamboo_wall_03_nor.jpg",  gfx::RGB);
        // rawMaterial.armMap = context->resourceManager.textureManager.load("assets/pbr-textures/Bamboo-Wall/bamboo_wall_03_arm.jpg",  gfx::RGB);

        material = processMaterial(rawMaterial, context->resourceManager, false);
    }

    {
        Transform& transform = world.addComponent<Transform>(wall);
        Mesh&      mesh      = world.addComponent<Mesh>(wall);
        Material&  material  = world.addComponent<Material>(wall);

        transform.position = glm::vec3(0.0f, 1.0f, -2.5f);
        transform.scale = 5.0f * glm::vec3(1.0f);

        mesh.meshIDs.push_back(
            context->resourceManager.meshManager.getQuad()
        );

        MaterialData rawMaterial {};

        rawMaterial.albedo    = context->resourceManager.textureManager.load("assets/pbr-textures/BrickWall/BrickReclaimedAlbedo.jpg",    gfx::SRGBA);
        rawMaterial.normal    = context->resourceManager.textureManager.load("assets/pbr-textures/BrickWall/BrickReclaimedNormal.png",    gfx::RGB);
        rawMaterial.metallic  = context->resourceManager.textureManager.load("assets/pbr-textures/BrickWall/BrickReclaimedMetallic.jpg",  gfx::RED);
        rawMaterial.roughness = context->resourceManager.textureManager.load("assets/pbr-textures/BrickWall/BrickReclaimedRoughness.jpg", gfx::RED);
        rawMaterial.ao        = context->resourceManager.textureManager.load("assets/pbr-textures/BrickWall/BrickReclaimedAO.jpg",        gfx::RED);        

        material = processMaterial(rawMaterial, context->resourceManager, false);
    }

    {
        Transform&  transform = world.addComponent<Transform>(light);
        Mesh&       mesh      = world.addComponent<Mesh>(light);
        Material&   material  = world.addComponent<Material>(light);
        PointLight& plight    = world.addComponent<PointLight>(light);

        transform.position = glm::vec3(2.0f);
        transform.scale = glm::vec3(0.25f);

        plight.color = colors::YELLOW;
        
        plight.constant = 1.0f;
        plight.linear = 0.001f;
        plight.quadratic = 0.016f;

        mesh.meshIDs.push_back(
            context->resourceManager.meshManager.getCube()
        );

        MaterialData rawMaterial {};
        rawMaterial.baseColor = plight.color;

        material = processMaterial(rawMaterial, context->resourceManager);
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

    const float movementSpeed = 1.0f;

    if (Input::isKeyPressed(GLFW_KEY_KP_8)) {

        Transform& transform = world.getComponent<Transform>(light);
        transform.position.y += movementSpeed * deltaTime;
    }
    if (Input::isKeyPressed(GLFW_KEY_KP_2)) {

        Transform& transform = world.getComponent<Transform>(light);
        transform.position.y -= movementSpeed * deltaTime;
    }

    if (Input::isKeyPressed(GLFW_KEY_KP_4)) {

        Transform& transform = world.getComponent<Transform>(light);
        transform.position.x -= movementSpeed * deltaTime;
    }
    if (Input::isKeyPressed(GLFW_KEY_KP_6)) {

        Transform& transform = world.getComponent<Transform>(light);
        transform.position.x += movementSpeed * deltaTime;
    }

    if (Input::isKeyPressed(GLFW_KEY_KP_7)) {

        Transform& transform = world.getComponent<Transform>(light);
        transform.position.z -= movementSpeed * deltaTime;
    }

    if (Input::isKeyPressed(GLFW_KEY_KP_9)) {

        Transform& transform = world.getComponent<Transform>(light);
        transform.position.z += movementSpeed * deltaTime;
    }

    computeAllTransforms(world);
}

void Scene1::render() {

    renderMesh(*context, world);
    // renderLight(*context, world);
}