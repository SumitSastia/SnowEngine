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
    TextureHandle armMap = 0U;
    TextureHandle ao = 0U;

    // Util
    gfx::materials::TYPES type;
};

struct MaterialPhong {

    glm::vec3 baseColor;

    ShaderHandle shaderID = 0U;

    TextureHandle albedo = 0U;
    TextureHandle normal = 0U;
    TextureHandle specular = 0U;
};

struct MaterialPBR {

    ShaderHandle shaderID = 0U;

    TextureHandle albedo = 0U;
    TextureHandle normal = 0U;
    TextureHandle metallic  = 0U;
    TextureHandle roughness = 0U;
    TextureHandle height = 0U;
    TextureHandle ao = 0U;
};

struct MaterialPBR_ARM {

    ShaderHandle shaderID = 0U;

    TextureHandle albedo = 0U;
    TextureHandle normal = 0U;
    TextureHandle armMap = 0U;
    TextureHandle height = 0U;
};