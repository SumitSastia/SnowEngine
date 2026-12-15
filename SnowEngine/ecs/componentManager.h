#pragma once

#include "component.h"
#include "componentPool.h"

#include <memory>
#include <typeindex>
#include <unordered_map>

class ComponentManager {

public:

    template <typename T>
    T& addComponent(const Entity entity);

    template <typename T>
    void removeComponent(const Entity entity);

    template <typename T>
    T& getComponent(const Entity entity);

    template <typename T>
    bool hasComponent(const Entity entity) const;
    
    template <typename T>
    ComponentPool<T>& getPool();

    template <typename T>
    const ComponentPool<T>& getPool() const;

private:

    std::unordered_map <std::type_index, std::unique_ptr<IComponentPool>> componentPools;
};

// --------------------------------------------------------------------------------------------- //

template <typename T>
ComponentPool<T>& ComponentManager::getPool() {

    const std::type_index typeID = typeid(T);

    auto it = componentPools.find(typeID);

    if (it == componentPools.end()) {
        Logger::abort("MISSING: {} Pool does not Exist!", getTypeName<T>());
    }

    return *static_cast<ComponentPool<T>*>(it->second.get());
}

template <typename T>
const ComponentPool<T>& ComponentManager::getPool() const {

    const std::type_index typeID = typeid(T);

    auto it = componentPools.find(typeID);

    if (it == componentPools.end()) {
        Logger::abort("MISSING: {} Pool does not Exist!", getTypeName<T>());
    }

    return *static_cast<ComponentPool<T>*>(it->second.get());
}

template <typename T>
T& ComponentManager::addComponent(const Entity entity) {

    const uint32_t index = entity.index;
    const std::type_index typeID = typeid(T);

    if (!componentPools.contains(typeID)) {
        componentPools[typeID] = std::make_unique<ComponentPool<T>>();
    }

    auto pool = static_cast<ComponentPool<T>*>(componentPools.at(typeID).get());

    T& component = pool->add(entity);

    // signatures[index].set(ComponentTypeID<T>::value);

    return component;
}

template <typename T>
void ComponentManager::removeComponent(const Entity entity) {

    const uint32_t index = entity.index;
    const std::type_index typeID = typeid(T);

    if (!componentPools.contains(typeID)) {

        Logger::error("REDUNDANT DELETION: {} Pool does not Exist!", getTypeName<T>());
        return;
    }

    auto pool = static_cast<ComponentPool<T>*>(componentPools.at(typeID).get());

    if (!pool->has(entity)) {
        
        Logger::error("REDUNDANT DELETION: Entity {} does not possess {}!", index, getTypeName<T>());
        return;
    }

    pool->remove(entity);

    // signatures[index].reset(ComponentTypeID<T>::value);
}

template <typename T>
T& ComponentManager::getComponent(const Entity entity) {

    const std::type_index typeID = typeid(T);

    if (!componentPools.contains(typeID)) {
        Logger::abort("MISSING: {} Pool does not Exist!", getTypeName<T>());
    }

    auto pool = static_cast<ComponentPool<T>*>(componentPools.at(typeID).get());

    if (!pool->has(entity)) {
        Logger::abort("MISSING: Entity {} does not possess {}!", entity.index, getTypeName<T>());
    }

    return pool->get(entity);
}

template <typename T>
bool ComponentManager::hasComponent(const Entity entity) const {

    const std::type_index typeID = typeid(T);

    if (!componentPools.contains(typeID)) {
        return false;
    }

    auto pool = static_cast<const ComponentPool<T>*>(componentPools.at(typeID).get());

    return pool->has(entity);
}