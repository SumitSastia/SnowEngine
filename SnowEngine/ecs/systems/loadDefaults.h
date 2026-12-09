#pragma once

#include "SnowEngine/core/context.h"

void loadDefaultMaterials(ResourceManager& context) {

    const uint32_t testShaderID = context.shaderManager.getID("test3D");

    const struct Material testMaterial { testShaderID };

    context.materialManager.loadMaterial(testMaterial);
}