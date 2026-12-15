#pragma once

#include "SnowEngine/ecs/world.h"
#include "SnowEngine/core/context.h"

#include "SnowEngine/ecs/components/transform.h"

void computeTransform(Transform& transform) {

    transform.model.matrix_4x4 = glm::translate(glm::mat4(1.0f), transform.position);

    transform.model.matrix_4x4 = glm::rotate(transform.model.matrix_4x4, glm::radians(transform.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    transform.model.matrix_4x4 = glm::rotate(transform.model.matrix_4x4, glm::radians(transform.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    transform.model.matrix_4x4 = glm::rotate(transform.model.matrix_4x4, glm::radians(transform.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));

    transform.model.matrix_4x4 = glm::scale(transform.model.matrix_4x4, transform.scale);
}

void computeAllTransforms(World& world) {

    ComponentPool<Transform>& transform_pool = world.getComponentManager().getPool<Transform>();
    std::vector<Transform>& components = transform_pool.getComponents();

    for (Transform& transform: components) {
        computeTransform(transform);
    }
}