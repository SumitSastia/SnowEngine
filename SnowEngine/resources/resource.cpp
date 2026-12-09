#include "resource.h"

#include "utils/logger.h"
#include "SnowEngine/ecs/systems/loadDefaults.h"

bool ResourceManager::initialize() {

    if (!shaderManager.initShaders()) {
        
        Logger::abort("FAILED TO INITIALIZE SHADER-MANAGER!");
        return false;
    }

    if (!meshManager.initialize()) {

        Logger::abort("FAILED TO INITIALIZE MESH-MANAGER!");
        return false;
    }

    if (!materialManager.initialize()) {

        Logger::abort("FAILED TO INITIALIZE MATERIAL-MANAGER!");
        return false;
    }

    loadDefaultMaterials(*this);

    return true;
}

void ResourceManager::destroy() {

    shaderManager.terminate();
    meshManager.terminate();
    materialManager.terminate();
}