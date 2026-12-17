#pragma once

#include "SnowEngine/resources/shaderManager.h"
#include "SnowEngine/resources/materialManager.h"
#include "SnowEngine/resources/textureManager.h"

namespace gfx::uniforms {

    void bindMesh(
        const Material& material,
        const Matrix4& model,
        const ShaderManager& shaderManager,
        const MaterialManager& materialManager,
        const TextureManager& textureManager
    ) {
        uint32_t textureUnit = 0U;

        switch (material.type) {

            case gfx::materials::PHONG:
            {
                const MaterialPhong& mat = materialManager.getPhong(material.materialID);
                const Shader& shader = shaderManager.get(mat.shaderID);

                shader.use();
                shader.setMat4("model", model);
                shader.setMat3("normalMatrix", model.getNormal());

                if (mat.albedo) {

                    shader.setInt("albedo", textureUnit);
                    textureManager.get(mat.albedo).bind(textureUnit++);
                }
                if (mat.normal) {

                    shader.setInt("normal", textureUnit);
                    textureManager.get(mat.normal).bind(textureUnit++);
                }
                if (mat.specular) {

                    shader.setInt("specular", textureUnit);
                    textureManager.get(mat.specular).bind(textureUnit++);
                }
                break;
            }

            case gfx::materials::PBR:
            {
                const MaterialPBR& mat = materialManager.getPBR(material.materialID);
                const Shader& shader = shaderManager.get(mat.shaderID);

                shader.use();
                shader.setMat4("model", model);
                shader.setMat3("normalMatrix", model.getNormal());

                if (mat.albedo) {

                    shader.setInt("albedo", textureUnit);
                    textureManager.get(mat.albedo).bind(textureUnit++);
                }
                if (mat.normal) {

                    shader.setInt("normal", textureUnit);
                    textureManager.get(mat.normal).bind(textureUnit++);
                }

                if (mat.metallic) {

                    shader.setInt("metallic", textureUnit);
                    textureManager.get(mat.metallic).bind(textureUnit++);
                }
                if (mat.roughness) {

                    shader.setInt("roughness", textureUnit);
                    textureManager.get(mat.roughness).bind(textureUnit++);
                }
                if (mat.ao) {

                    shader.setInt("ao", textureUnit);
                    textureManager.get(mat.ao).bind(textureUnit++);
                }
                if (mat.height) {

                    shader.setFloat("height_scale", 0.05f);
                    shader.setInt("height", textureUnit);
                    textureManager.get(mat.height).bind(textureUnit++);
                }
                break;
            }

            case gfx::materials::ARM_PBR:
            {
                const MaterialPBR_ARM& mat = materialManager.getPBR_ARM(material.materialID);
                const Shader& shader = shaderManager.get(mat.shaderID);

                shader.use();
                shader.setMat4("model", model);
                shader.setMat3("normalMatrix", model.getNormal());

                if (mat.albedo) {

                    shader.setInt("albedo", textureUnit);
                    textureManager.get(mat.albedo).bind(textureUnit++);
                }
                if (mat.normal) {

                    shader.setInt("normal", textureUnit);
                    textureManager.get(mat.normal).bind(textureUnit++);
                }

                if (mat.armMap) {

                    shader.setInt("armMap", textureUnit);
                    textureManager.get(mat.armMap).bind(textureUnit++);
                }
                break;
            }

            case gfx::materials::COLORED:
            {
                const MaterialPhong& mat = materialManager.getPhong(material.materialID);
                const Shader& shader = shaderManager.get(mat.shaderID);

                shader.use();
                shader.setMat4("model", model);
                shader.setVec3("color", mat.baseColor);
                break;
            }
        }        
    }
}