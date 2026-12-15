#pragma once

#include <glm/glm.hpp>
#include "SnowEngine/resources/shader_config.h"

typedef uint32_t ShaderHandle;
typedef uint32_t TextureHandle;

struct MaterialData {

    glm::vec3 baseColor { 1.0f };

    ShaderHandle shaderID = DEFAULT_SHADER_ID;

    // Necessary
    TextureHandle albedo = 0U;
    TextureHandle normal = 0U;
    
    // Phong
    TextureHandle specular = 0U;

    // PBR
    TextureHandle metallic  = 0U;
    TextureHandle roughness = 0U;
    TextureHandle height = 0U;
};