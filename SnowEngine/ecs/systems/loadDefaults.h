#pragma once

#include "SnowEngine/core/context.h"

void loadDefaultMaterials(ResourceManager& context) {

    const uint32_t testShaderID = context.shaderManager.getHandle("test3D");

    struct MaterialData testMaterial;
    testMaterial.shaderID = testShaderID;

    context.materialManager.loadMaterial(testMaterial);
}