#include "materialManager.h"

#include "utils/assert.h"
#include "utils/logger.h"

const MaterialHandle MaterialManager::getMatID() {

    SNOW_ASSERT (
        lastFreeMaterial < MAX_MATERIALS,
        "MAX_TEXTURES ALLOCATION REACHED!"
    )

    return lastFreeMaterial++;
}

MaterialHandle MaterialManager::loadMaterial(MaterialData material) {

    const uint32_t materialID = this->getMatID();
    materials.try_emplace(materialID);

    MaterialData& newMaterial = materials.at(materialID);
    newMaterial = std::move(material);

    return materialID;
}

const MaterialData& MaterialManager::get(const MaterialHandle handle) const {

    auto it = materials.find(handle);

    if (it == materials.end()) {
        Logger::abort("Unknown Material: ID '{}'", handle);
    }

    return it->second;
}