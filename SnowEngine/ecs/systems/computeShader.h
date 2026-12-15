#pragma once

#include "SnowEngine/resources/shader_config.h"
#include "SnowEngine/resources/resource.h"

MaterialHandle processMaterial(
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
        if (materialData.roughness) textureBits += gfx::textures::ROUGHENSS;

        // CATEGORIZE

        switch (textureBits) {

            case gfx::shaders::PHONG:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "phong3D" : "phong2D");
                break;

            case gfx::shaders::PBR:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "pbr3D" : "pbr2D");
                break;

            case gfx::shaders::N_PBR:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "pbrNorm3D" : "pbrNorm2D");
                break;

            case gfx::shaders::HN_PBR:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "pbrHeight3D" : "pbrHeight2D");
                break;

            default:
                materialData.shaderID = resourceManager.shaderManager.getHandle(is3D? "albedo3D" : "albedo2D");
                break;
        }
    }

    return resourceManager.materialManager.loadMaterial(materialData);
}