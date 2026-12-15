#pragma once

#include "SnowEngine/ecs/world.h"
#include "SnowEngine/core/context.h"

#include "SnowEngine/ecs/components/transform.h"
#include "SnowEngine/ecs/components/pointLight.h"
#include "SnowEngine/renderer/buffers/pointLightBuffer.h"

// void computeTransform(Transform& transform) {

//     transform.model.matrix_4x4 = glm::translate(glm::mat4(1.0f), transform.position);

//     transform.model.matrix_4x4 = glm::rotate(transform.model.matrix_4x4, glm::radians(transform.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
//     transform.model.matrix_4x4 = glm::rotate(transform.model.matrix_4x4, glm::radians(transform.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
//     transform.model.matrix_4x4 = glm::rotate(transform.model.matrix_4x4, glm::radians(transform.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));

//     transform.model.matrix_4x4 = glm::scale(transform.model.matrix_4x4, transform.scale);
// }

void updatePointLights(const World& world, PointLightUBO& plightUBO) {

    const auto& transform_pool = world.getComponentManager().getPool<Transform>();
    const auto& light_pool = world.getComponentManager().getPool<PointLight>();

    const std::vector<PointLight>& components = light_pool.getComponents();

    uint32_t lightCount = components.size();

    if (lightCount > MAX_LIGHTS) {
        Logger::abort("POINTLIGHTS MAX_SIZE REACHED!");
    }

    const auto& entities = light_pool.getEntities();

    std::vector <core::buffers::PointLightRAW> bufferData(lightCount);

    for (uint32_t i = 0; i < lightCount; i++) {

        const Entity entity = entities[i];

        if (!transform_pool.has(entity)) {
            // Logger::abort("Entity {} has PointLight-Component but not Transform-Component!", entity);
        }

        bufferData[i].position = transform_pool.get(entity).position;

        bufferData[i].color = components[i].color;

        bufferData[i].constant = components[i].constant;
        bufferData[i].linear = components[i].linear;
        bufferData[i].quadratic = components[i].quadratic;
    }

    plightUBO.update(bufferData);
}