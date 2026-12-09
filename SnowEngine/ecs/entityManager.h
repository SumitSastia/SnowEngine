#pragma once

#include "entity.h"
#include "component.h"

#include <vector>
#include <unordered_map>

class EntityManager {

public:

    Entity& createEntity();
    void destroyEntity(Entity entity);

    uint32_t totalEntites() const { return lastEntity; }

private:

    uint32_t lastEntity = 0U;
    std::vector <Entity> entities;

    std::unordered_map <uint32_t, ComponentSignature> signatures;
};