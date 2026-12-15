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

    //-------------------------------------------------//

    EntityManager&    getEntityManager()    { return entityManager; }
    ComponentManager& getComponentManager() { return componentManager; }

    const EntityManager&    getEntityManager()    const { return entityManager; }
    const ComponentManager& getComponentManager() const { return componentManager; }

private:

    EntityManager    entityManager;
    ComponentManager componentManager;
};