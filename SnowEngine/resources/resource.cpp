#include "resource.h"

#include "utils/logger.h"
#include "SnowEngine/ecs/systems/loadDefaults.h"

ResourceManager::ResourceManager() {

    loadDefaultMaterials(*this);
}