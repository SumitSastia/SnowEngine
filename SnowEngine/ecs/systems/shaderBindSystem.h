#pragma once

#include "SnowEngine/resources/shaderManager.h"
#include "SnowEngine/resources/materialManager.h"
#include "SnowEngine/resources/textureManager.h"

namespace gfx::uniforms {

    void bindLight(
        const uint32_t materialID,
        const Matrix4& model,
        const ShaderManager& shaderManager,
        const MaterialManager& materialManager
    ) {
        const MaterialData& material = materialManager.get(materialID);
        const Shader&       shader   = shaderManager.get(material.shaderID);

        shader.use();
        shader.setMat4("model", model);
        shader.setVec3("lightColor", material.baseColor);
    }

    void bindMesh(
        const uint32_t materialID,
        const Matrix4& model,
        const ShaderManager& shaderManager,
        const MaterialManager& materialManager,
        const TextureManager& textureManager
    ) {
        const MaterialData& material = materialManager.get(materialID);
        const Shader& shader = shaderManager.get(material.shaderID);

        shader.use();
        shader.setMat4("model", model);
        shader.setMat3("normalMatrix", model.getNormal());

        uint32_t textureUnit = 0U;

        if (material.albedo) {
            
            shader.setInt("albedo", textureUnit);
            textureManager.get(material.albedo).bind(textureUnit++);
        }
        if (material.normal) {

            shader.setInt("normal", textureUnit);
            textureManager.get(material.normal).bind(textureUnit++);
        }

        // Phong
        if (material.specular) {

            shader.setInt("specular", textureUnit);
            textureManager.get(material.specular).bind(textureUnit++);
        }

        // PBR
        if (material.metallic) {

            shader.setInt("metallic", textureUnit);
            textureManager.get(material.metallic).bind(textureUnit++);
        }
        if (material.roughness) {

            shader.setInt("roughness", textureUnit);
            textureManager.get(material.roughness).bind(textureUnit++);
        }
        if (material.height) {

            shader.setFloat("height_scale", 0.05f);
            shader.setInt("height", textureUnit);
            textureManager.get(material.height).bind(textureUnit++);
        }
    }
}