#include "materialManager.h"

#include "utils/assert.h"
#include "utils/logger.h"

#include "SnowEngine/resources/shader_config.h"

const MaterialHandle MaterialManager::getPhongID() {

    SNOW_ASSERT (
        lastMaterialPhong < MAX_MATERIALS,
        "MAX_TEXTURES ALLOCATION REACHED!"
    )

    return lastMaterialPhong++;
}

const MaterialHandle MaterialManager::getPBRID() {

    SNOW_ASSERT (
        lastMaterialPBR < MAX_MATERIALS,
        "MAX_TEXTURES ALLOCATION REACHED!"
    )

    return lastMaterialPBR++;
}

const MaterialHandle MaterialManager::getPBR_ARMID() {

    SNOW_ASSERT (
        lastMaterialPBR_ARM < MAX_MATERIALS,
        "MAX_TEXTURES ALLOCATION REACHED!"
    )

    return lastMaterialPBR_ARM++;
}

Material MaterialManager::loadMaterial(MaterialData material) {

    uint32_t materialID = 0U;

    switch (material.type) {

        case gfx::materials::PHONG:
        {
            materialID = this->getPhongID();
            phongMaterials.try_emplace(materialID);

            MaterialPhong& newMaterial = phongMaterials.at(materialID);

            newMaterial.shaderID  = material.shaderID;
            newMaterial.baseColor = material.baseColor;
            newMaterial.albedo    = material.albedo;
            newMaterial.normal    = material.normal;
            newMaterial.specular  = material.specular;
            break;
        }

        case gfx::materials::PBR:
        {
            materialID = this->getPBRID();
            pbrMaterials.try_emplace(materialID);

            MaterialPBR& newMaterial = pbrMaterials.at(materialID);

            newMaterial.shaderID  = material.shaderID;
            newMaterial.albedo    = material.albedo;
            newMaterial.normal    = material.normal;
            newMaterial.metallic  = material.metallic;
            newMaterial.roughness = material.roughness;
            newMaterial.height    = material.height;
            newMaterial.ao        = material.ao;
            break;
        }

        case gfx::materials::ARM_PBR:
        {
            materialID = this->getPBR_ARMID();
            arm_pbrMaterials.try_emplace(materialID);

            MaterialPBR_ARM& newMaterial = arm_pbrMaterials.at(materialID);

            newMaterial.shaderID = material.shaderID;
            newMaterial.albedo   = material.albedo;
            newMaterial.normal   = material.normal;
            newMaterial.armMap   = material.armMap;
            break;
        }

        case gfx::materials::COLORED:
        {
            materialID = this->getPhongID();
            phongMaterials.try_emplace(materialID);

            MaterialPhong& newMaterial = phongMaterials.at(materialID);

            newMaterial.shaderID  = material.shaderID;
            newMaterial.baseColor = material.baseColor;
            break;
        }
    }

    return { materialID, material.type };
}

const MaterialPhong& MaterialManager::getPhong(const MaterialHandle handle) const {

    auto it = phongMaterials.find(handle);

    if (it == phongMaterials.end()) {
        Logger::abort("Unknown Phong-Material: ID '{}'", handle);
    }

    return it->second;
}

const MaterialPBR& MaterialManager::getPBR(const MaterialHandle handle) const {

    auto it = pbrMaterials.find(handle);

    if (it == pbrMaterials.end()) {
        Logger::abort("Unknown PBR-Material: ID '{}'", handle);
    }

    return it->second;
}

const MaterialPBR_ARM& MaterialManager::getPBR_ARM(const MaterialHandle handle) const {

    auto it = arm_pbrMaterials.find(handle);

    if (it == arm_pbrMaterials.end()) {
        Logger::abort("Unknown PBR_ARM-Material: ID '{}'", handle);
    }

    return it->second;
}