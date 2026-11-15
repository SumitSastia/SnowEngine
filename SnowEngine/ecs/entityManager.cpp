#include "entityManager.h"

Entity& EntityManager::createEntity() {

    entities.push_back(
        { lastEntity++, 0U }
    );

    return entities.back();
}

void EntityManager::destroyEntity(Entity entity) {

}