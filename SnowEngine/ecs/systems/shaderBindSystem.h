#pragma once

#include "SnowEngine/resources/shaderManager.h"
#include "SnowEngine/resources/materialManager.h"

void bindShaderUniforms(
    const uint32_t materialID,
    const ShaderManager& shaderManager,
    const MaterialManager& materialManager
) {
    const Material& material = materialManager.get(materialID);
    const Shader&   shader   = shaderManager.get(material.shaderID);

    shader.use();
    shader.setMat4("model", glm::mat4(1.0f));

    // Bind Material to Shader
}