#pragma once

#include "SnowEngine/resources/shader_config.h"
#include "SnowEngine/resources/resource.h"

Material processMaterial(
    MaterialData& materialData,
    ResourceManager& resourceManager,
    const bool is3D = true
) {
    // PREPROCESS MATERIAL

    if (materialData.shaderID == DEFAULT_SHADER_ID) {

        uint16_t textureBits = 0U;

        if (materialData.albedo)    textureBits += gfx::textures::ALBEDO;
        if (materialData.normal)    textureBits += gfx::textures::NORMAL;
        if (materialData.height)    textureBits += gfx::textures::HEIGHT;
        if (materialData.metallic)  textureBits += gfx::textures::METALLIC;
        if (materialData.roughness) textureBits += gfx::textures::ROUGHNESS;
        if (materialData.ao)        textureBits += gfx::textures::AO;
        if (materialData.armMap)    textureBits += gfx::textures::ARM_MAP;

        // CATEGORIZE

        switch (textureBits) {

            case gfx::shaders::PHONG:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "phong3D" : "phong2D");
                materialData.type = gfx::materials::PHONG;
                break;

            case gfx::shaders::PBR:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "pbr3D" : "pbr2D");
                materialData.type = gfx::materials::PBR;
                break;

            case gfx::shaders::N_PHONG:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "phongNorm3D" : "phongNorm2D");
                materialData.type = gfx::materials::PHONG;
                break;

            case gfx::shaders::N_PBR:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "pbrNorm3D" : "pbrNorm2D");
                materialData.type = gfx::materials::PBR;
                break;

            case gfx::shaders::HN_PBR:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "pbrHeight3D" : "pbrHeight2D");
                materialData.type = gfx::materials::PBR;
                break;

            case gfx::shaders::HN_PHONG:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "phongHeight3D" : "phongHeight2D");
                materialData.type = gfx::materials::PHONG;
                break;

            case gfx::shaders::AO_PBR:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "pbrAO3D" : "pbrAO2D");
                materialData.type = gfx::materials::PBR;
                break;

            case gfx::shaders::ARM_PBR:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "pbrARM3D" : "pbrARM2D");
                materialData.type = gfx::materials::ARM_PBR;
                break;

            default:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "color3D" : "color2D");
                materialData.type = gfx::materials::COLORED;
                break;
        }
    }

    return resourceManager.materialManager.loadMaterial(materialData);
}