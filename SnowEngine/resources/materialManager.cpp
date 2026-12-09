#include "materialManager.h"

#include "utils/logger.h"

bool MaterialManager::initialize() {
    return true;
}

void MaterialManager::terminate() {

    for (auto& material: materials) {
        material.second.destroy();
    }

    materials.clear();
}

uint32_t MaterialManager::loadMaterial(const Material& material) {

    const uint32_t materialID = this->getID();
    
    materials.insert({ materialID, material });

    return materialID;
}

const Material& MaterialManager::get(const uint32_t materialID) const {

    auto it = materials.find(materialID);

    if (it == materials.end()) {
        Logger::abort("Unknown Material: ID '{}'", materialID);
    }

    return it->second;
}