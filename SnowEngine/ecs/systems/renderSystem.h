#pragma once

#include "SnowEngine/core/context.h"

#include "SnowEngine/ecs/world.h"

#include "SnowEngine/ecs/components/transformComponent.h"
#include "SnowEngine/ecs/components/meshComponent.h"

#include "shaderBindSystem.h"

void renderMesh(const EngineContext& context, const World& world) {

    const auto& transform_pool = world.getComponentManager().getPool<TransformComponent>();
    const auto& mesh_pool      = world.getComponentManager().getPool<MeshComponent>();
    const auto& material_pool  = world.getComponentManager().getPool<MaterialComponent>();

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

        bindShaderUniforms(
            material.materialID,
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