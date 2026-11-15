#pragma once

#include "entityManager.h"
#include "componentManager.h"

class World {

public:

    Entity& createEntity() {
        return entityManager.createEntity();
    }

    void destroyEntity(Entity entity) {
        entityManager.destroyEntity(entity);
    }

    //-------------------------------------------------//

    template <typename T>
    T& addComponent(const Entity entity) {
        return componentManager.addComponent<T>(entity);
    }

    template <typename T>
    void removeComponent(const Entity entity) {
        componentManager.removeComponent<T>(entity);
    }

    template <typename T>
    T& getComponent(const Entity entity) {
        return componentManager.getComponent<T>(entity);
    }

    template <typename T>
    bool hasComponent(const Entity entity) const {
        return componentManager.hasComponent<T>(entity);
    }

private:

    EntityManager entityManager;
    ComponentManager componentManager;
};