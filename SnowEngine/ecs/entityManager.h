#pragma once

#include <vector>

#include "entity.h"

class EntityManager {

public:

    Entity& createEntity();
    void destroyEntity(Entity entity);

private:

    uint32_t lastEntity = 0U;
    std::vector <Entity> entities;
};