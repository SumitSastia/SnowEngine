#pragma once

#include "SnowEngine/core/context.h"

#include "SnowEngine/ecs/world.h"

#include "SnowEngine/ecs/components/transform.h"
#include "SnowEngine/ecs/components/mesh.h"
#include "SnowEngine/ecs/components/pointLight.h"

#include "shaderBindSystem.h"

void renderMesh(const EngineContext& context, const World& world) {

    const auto& transform_pool = world.getComponentManager().getPool<Transform>();
    const auto& mesh_pool      = world.getComponentManager().getPool<Mesh>();
    const auto& material_pool  = world.getComponentManager().getPool<Material>();

    const auto& entities   = mesh_pool.getEntities();
    const auto& components = mesh_pool.getComponents();

    const uint32_t totalSize = components.size();

    for (uint32_t i = 0; i < totalSize; i++) {

        const Entity entity = entities[i];

        if (!transform_pool.has(entity)) continue;
        if (!material_pool.has(entity)) continue;

        const auto& mesh = components[i];
        const auto& transform = transform_pool.get(entity);
        const auto& material  = material_pool.get(entity);

        gfx::uniforms::bindMesh(
            material.materialID,
            transform.model,
            context.resourceManager.shaderManager,
            context.resourceManager.materialManager,
            context.resourceManager.textureManager
        );

        for (const auto& meshID: mesh.meshIDs) {

            context.renderer.drawMesh(
                context.resourceManager.meshManager.getMesh(meshID),
                transform.model
            );
        }
    }
}

void renderLight(const EngineContext& context, const World& world) {

    const auto& transform_pool = world.getComponentManager().getPool<Transform>();
    const auto& mesh_pool      = world.getComponentManager().getPool<Mesh>();
    const auto& material_pool  = world.getComponentManager().getPool<Material>();
    const auto& light_pool     = world.getComponentManager().getPool<PointLight>();

    const auto& entities   = light_pool.getEntities();
    const auto& components = light_pool.getComponents();

    const uint32_t totalSize = components.size();

    for (uint32_t i = 0; i < totalSize; i++) {

        const Entity entity = entities[i];

        if (!transform_pool.has(entity)) continue;
        if (!mesh_pool.has(entity)) continue;
        if (!material_pool.has(entity)) continue;

        const auto& transform = transform_pool.get(entity);
        const auto& mesh = mesh_pool.get(entity);
        const auto& material  = material_pool.get(entity);

        gfx::uniforms::bindLight(
            material.materialID,
            transform.model,
            context.resourceManager.shaderManager,
            context.resourceManager.materialManager
        );

        for (const auto& meshID: mesh.meshIDs) {

            context.renderer.drawMesh(
                context.resourceManager.meshManager.getMesh(meshID),
                transform.model
            );
        }
    }
}