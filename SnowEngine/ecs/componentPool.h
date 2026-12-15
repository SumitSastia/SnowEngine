#pragma once

#include <vector>

#include "entity.h"
#include "utils/logger.h"
#include "utils/typeUtils.h"

class IComponentPool {

public:
    virtual ~IComponentPool() = default;
};

template <typename T>
class ComponentPool : public IComponentPool {

public:

    T& add(const Entity entity);
    void remove(const Entity entity);

    T& get(const Entity entity);
    const T& get(const Entity entity) const;

    bool has(const Entity entity) const;

    std::vector<T>& getComponents() {
        return components;
    }

    const std::vector<T>& getComponents() const {
        return components;
    }

    const std::vector<Entity>& getEntities() const {
        return entities;
    }

private:

    std::vector <T> components;
    std::vector <Entity> entities;
    std::vector <uint32_t> sparse;
};

// --------------------------------------------------------------------------------------------- //

template <typename T>
T& ComponentPool<T>::add(const Entity entity) {

    const uint32_t index = entity.index;

    if (index >= sparse.size()) {
        sparse.resize(index + 1, 0);
    }

    if (sparse[index] != 0) {
        Logger::abort("Entity {} already has {}!", index, getTypeName<T>());
    }

    components.emplace_back();
    entities.emplace_back(index);

    sparse[index] = components.size();

    return components.back();
}

template <typename T>
void ComponentPool<T>::remove(const Entity entity) {

    const uint32_t index = entity.index;

    if (index >= sparse.size() || sparse[index] == 0) {
        Logger::abort("REDUNDANT DELETION: Entity {} does not possess {}!", index, getTypeName<T>());
    }

    const uint32_t packedIndex = sparse[index] - 1;
    const uint32_t lastIndex   = components.size() - 1;

    // Move the last component into the removed component's position
    if (packedIndex != lastIndex) {

        components[packedIndex] = std::move(components[lastIndex]);
        entities[packedIndex]   = entities[lastIndex];

        sparse[(entities[packedIndex]).index] = packedIndex + 1;
    }

    components.pop_back();
    entities.pop_back();

    sparse[index] = 0;
}

template <typename T>
T& ComponentPool<T>::get(const Entity entity) {

    const uint32_t index = entity.index;

    if (index >= sparse.size() || sparse[index] == 0) {
        Logger::abort("MISSING: Entity {} does not possess {}!", index, getTypeName<T>());
    }

    return components[sparse[index] - 1];
}

template <typename T>
const T& ComponentPool<T>::get(const Entity entity) const {
    
    const uint32_t index = entity.index;

    if (index >= sparse.size() || sparse[index] == 0) {
        Logger::abort("MISSING: Entity {} does not possess {}!", index, getTypeName<T>());
    }

    return components[sparse[index] - 1];
}

template <typename T>
bool ComponentPool<T>::has(const Entity entity) const {
    
    const uint32_t index = entity.index;

    if (index >= sparse.size() || sparse[index] == 0) {
        return false;
    }

    return true;
}
