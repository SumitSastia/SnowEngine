#include "resource.h"

#include "utils/logger.h"

bool ResourceManager::initialize() {

    if (!shaderManager.initShaders()) {
        
        Logger::abort("FAILED TO INITIALIZE SHADER-MANAGER!");
        return false;
    }

    if (!meshManager.initialize()) {

        Logger::abort("FAILED TO INITIALIZE MESH-MANAGER!");
        return false;
    }

    return true;
}

void ResourceManager::destroy() {

    shaderManager.terminate();
    meshManager.terminate();
}