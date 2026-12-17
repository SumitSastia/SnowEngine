#include "shaderManager.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include "utils/assert.h"
#include "utils/logger.h"
#include "utils/fileUtils.h"

#include <vector>
#include <utility>

#include "SnowEngine/core/window.h"

struct DefaultShaders {

    std::string name;
    std::string vertPath;
    std::string fragPath;

    DefaultShaders(
        std::string name,
        std::string vertPath,
        std::string fragPath
    ):
        name(name),
        vertPath(vertPath),
        fragPath(fragPath) {
    }
};

struct DefaultGeomShaders {

    std::string name;
    std::string vertPath;
    std::string geomPath;
    std::string fragPath;

    DefaultGeomShaders(
        std::string name,
        std::string vertPath,
        std::string geomPath,
        std::string fragPath
    ):
        name(name),
        vertPath(vertPath),
        geomPath(geomPath),
        fragPath(fragPath) {
    }
};

struct DefaultComputeShaders {

    std::string name;
    std::string compPath;

    DefaultComputeShaders(
        std::string name,
        std::string compPath
    ):
        name(name),
        compPath(compPath) {
    }
};

// --------------------------------------------------------------------------------------------- //

const std::vector <DefaultShaders> default_shaders = {

    // 3D Shaders

    { "test3D",   "ecs/generic3d.vert", "ecs/test.frag"   },
    { "light3D",  "lights/ecs.vert",    "lights/ecs.frag" },

    { "color3D",  "obj3d/simple3d.vert", "color/color.frag"  },
    { "albedo3D", "obj3d/albedo3d.vert", "color/albedo.frag" },
    
    { "phong3D",       "obj3d/generic3d.vert", "phong/phong.frag"       },
    { "phongNorm3D",   "obj3d/norm3d.vert",    "phong/normPhong.frag"   },
    { "phongHeight3D", "obj3d/height3d.vert",  "phong/heightPhong.frag" },
    
    { "pbr3D",       "obj3d/generic3d.vert", "pbr/pbr.frag"     },
    { "pbrNorm3D",   "obj3d/norm3d.vert",    "pbr/normPbr.frag" },
    { "pbrAO3D",     "obj3d/norm3d.vert",    "pbr/aoPbr.frag"   },
    { "pbrARM3D",    "obj3d/norm3d.vert",    "pbr/armPbr.frag"  },
    { "pbrHeight3D", "obj3d/height3d.vert",  "pbr/height.frag"  },

    { "color2D",  "obj2d/simple2d.vert", "color/color.frag"  },
    { "albedo2D", "obj2d/albedo2d.vert", "color/albedo.frag" },

    { "phong2D",       "obj2d/generic2d.vert", "phong/phong.frag"       },
    { "phongNorm2D",   "obj2d/norm2d.vert",    "phong/normPhong.frag"   },
    { "phongHeight2D", "obj2d/height2d.vert",  "phong/heightPhong.frag" },
    
    { "pbr2D",       "obj2d/generic2d.vert", "pbr/pbr.frag"     },
    { "pbrNorm2D",   "obj2d/norm2d.vert",    "pbr/normPbr.frag" },
    { "pbrAO2D",     "obj2d/norm2d.vert",      "pbr/aoPbr.frag" },
    { "pbrARM2D",    "obj2d/norm2d.vert",    "pbr/armPbr.frag"  },
    { "pbrHeight2D", "obj2d/height2d.vert",  "pbr/height.frag"  },

    // { "phong3D",     "ecs/generic3d.vert",  "ecs/phong.frag" },
    // { "phongNorm3D", "ecs/norm3d.vert",     "ecs/normPhong.frag" },
    // { "phongInst3D", "ecs/instance3d.vert", "ecs/phong.frag" },
    
    // { "pbr3D",     "ecs/generic3d.vert",  "ecs/pbr.frag" },
    // { "pbrNorm3D", "ecs/norm3d.vert",     "ecs/normPbr.frag" },
    // { "pbrInst3D", "ecs/instance3d.vert", "ecs/pbr.frag" },

    // { "gbuffer3D",     "deferred/gbuffer3d.vert", "deferred/ecs_gbuffer.frag" },
    // { "gbufferNorm3D", "deferred/gbuffer_normalTex3d.vert", "deferred/gbuffer_normalTex.frag" },
    // { "gbufferInst3D", "deferred/gbufferInst.vert", "deferred/ecs_gbuffer.frag" },

    // 2D Shaders

    // { "albedo2D", "ecs/generic2d.vert", "ecs/albedo.frag" },

    // { "phong2D",     "ecs/generic2d.vert",  "ecs/phong.frag" },
    // { "phongNorm2D", "ecs/norm2d.vert",     "ecs/normPhong.frag" },
    // { "phongInst2D", "ecs/instance2d.vert", "ecs/phong.frag" },

    // { "pbr2D",     "ecs/generic2d.vert",  "ecs/pbr.frag" },
    // { "pbrNorm2D", "ecs/norm2d.vert",     "ecs/normPbr.frag" },
    // { "pbrInst2D", "ecs/instance2d.vert", "ecs/pbr.frag" },

    // { "gbuffer2D",     "deferred/gbuffer2d.vert", "deferred/ecs_gbuffer.frag" },
    // { "gbufferNorm2D", "deferred/gbuffer_normalTex2d.vert", "deferred/gbuffer_normalTex.frag" },

    // { "parallax2D", "ecs/p2d.vert", "ecs/p2d.frag" },
    // { "cloth2D", "cloth/cloth.vert", "cloth/cloth.frag" },

    // Utils

    { "text", "text/text.vert", "text/text.frag" },
    { "line", "line/line.vert", "line/line.frag" },
    
    { "wireframe3D", "wireframe/generic3d.vert", "wireframe/wireframe.frag" },
    { "skybox", "cubeMap/env.vert", "cubeMap/env.frag" },

    { "particle_colored",  "particles/particle.vert", "particles/particle_colored.frag" },
    { "particle_textured", "particles/particle.vert", "particles/particle_textured.frag" },

    { "softParticle_colored",  "particles/particle.vert", "particles/particle_colored_soft.frag" },
    { "softParticle_textured", "particles/particle.vert", "particles/particle_textured_soft.frag" },

    { "particleInst_colored",  "particles/instance.vert", "particles/particle_colored.frag" },
    { "particleInst_textured", "particles/instance.vert", "particles/particle_textured.frag" },

    { "softParticleInst_colored",  "particles/instance.vert", "particles/particle_colored_soft.frag" },
    { "softParticleInst_textured", "particles/instance.vert", "particles/particle_textured_soft.frag" },

    { "gpu_particles",  "particles/gpuParticle.vert", "particles/gpuParticle.frag" },

    // Shadow

    {
        "directLightShadow",
        "directShadow/directShadow.vert",
        "directShadow/directShadow.frag"
    },
    {
        "directLightShadow_instanced",
        "directShadow/directShadowInstanced.vert",
        "directShadow/directShadow.frag"
    },

    // FrameBuffer

    { "frame_default", "frameBuffs/default_fb.vert", "frameBuffs/default_fb.frag" },
    { "frame_hdr",     "frameBuffs/default_fb.vert", "frameBuffs/hdr_frame.frag" },
    { "frame_bloom",   "frameBuffs/default_fb.vert", "frameBuffs/bloom.frag" },
    { "frame_blur",    "frameBuffs/default_fb.vert", "frameBuffs/blur.frag" },
    { "frame_depth",   "frameBuffs/default_fb.vert", "frameBuffs/depth.frag" },

    { "equirect_to_cubemap", "cubeMap/rect2cube.vert", "cubeMap/rect2cube.frag" },
    { "blur_cubemap",        "cubeMap/env.vert", "cubeMap/convolution.frag" },
    { "prefilter_cubemap",   "cubeMap/env.vert", "cubeMap/prefilter.frag" },

    { "brdf", "frameBuffs/default_fb.vert", "cubeMap/brdf.frag" },
    { "ssao", "frameBuffs/default_fb.vert", "ssao/ssao.frag" },
    { "ssao_blur", "frameBuffs/default_fb.vert", "ssao/ssaoBlur.frag" },

    // { "deferredRendering", "frameBuffs/default_fb.vert", "frameBuffs/deferred.frag" }
};

const std::vector <DefaultGeomShaders> default_shaders_geom = {

    {
        "pointLightShadow",
        "pointShadow/shadow.vert",
        "pointShadow/shadow.geom",
        "pointShadow/shadow.frag"
    },
    {
        "pointLightShadow_instanced",
        "pointShadow/instancedShadow.vert",
        "pointShadow/shadow.geom",
        "pointShadow/shadow.frag"
    }
};

const std::vector <DefaultComputeShaders> default_shaders_comp = {

    { "ssbo_particles", "compute/updateParticle.comp" }
};

// --------------------------------------------------------------------------------------------- //

// std::unordered_map <std::string, Shader> ShaderManager::loadedShaders {};

// --------------------------------------------------------------------------------------------- //

ShaderManager::ShaderManager() {

    const std::string basePath = "../shaders/";

    for (const auto& shader: default_shaders) {

        ShaderManager::load(
            shader.name,
            basePath + shader.vertPath,
            basePath + shader.fragPath
        );
    }

    for (const auto& shader: default_shaders_geom) {

        ShaderManager::load(
            shader.name,
            basePath + shader.vertPath,
            basePath + shader.geomPath,
            basePath + shader.fragPath
        );
    }
    
    for (const auto& shader: default_shaders_comp) {

        ShaderManager::load(
            shader.name,
            basePath + shader.compPath
        );
    }

    // Uniform Objects //

    const Shader& shader = ShaderManager::get("text");
    const glm::mat4 projection = glm::ortho(0.0f, (float)WINDOW_W, 0.0f, (float)WINDOW_H);

    shader.use();
    shader.setMat4("projection", projection);
}

bool ShaderManager::duplicateShader(const std::string name) {

    auto it = references.find(name);

    if (it != references.end()) {

        Logger::warn("'{}' SHADER ALREADY LOADED!\nLATEST-SHADER DISREGARDED", name);
        return true;
    }

    return false;
}

const ShaderHandle ShaderManager::getShaderID() {

    SNOW_ASSERT (
        lastShaderID < MAX_SHADERS,
        "MAX_SHADERS ALLOCATION REACHED!"
    )

    return lastShaderID++;
}

ShaderHandle ShaderManager::getHandle(const std::string name) const {

    auto it = references.find(name);

    if (it == references.end()) {

        Logger::abort("Unknown shader: '{}'", name);
        std::unreachable();
    }

    return it->second;
}

const Shader& ShaderManager::get(const std::string name) const {
    
    auto it = references.find(name);

    if (it == references.end()) {

        Logger::abort("Unknown shader: '{}'", name);
        std::unreachable();
    }

    return loadedShaders.at(it->second);
}

const Shader& ShaderManager::get(const ShaderHandle shaderID) const {
    
    auto it = loadedShaders.find(shaderID);

    if (it == loadedShaders.end()) {

        Logger::abort("Unknown shader with ID: '{}'", shaderID);
        std::unreachable();
    }

    return loadedShaders.at(shaderID);
}

// void ShaderManager::terminate() {

//     for (auto& shader: loadedShaders) {
//         shader.second.destroy();
//     }

//     loadedShaders.clear();
// }

// --------------------------------------------------------------------------------------------- //

const Shader& ShaderManager::load(
    const std::string name,
    const std::string& compPath
) {
    const bool success = loadString(name, loadFile(compPath));

    SNOW_ASSERT (
        success,
        std::string("ERROR::INVALID CODE INSIDE THE COMPUTE SHADER!\n") + compPath
    )

    return loadedShaders.at(references.at(name));
}

const Shader& ShaderManager::load(
    const std::string name,
    const std::string& vertPath,
    const std::string& fragPath
) {
    const bool success = loadString(name, loadFile(vertPath), loadFilePreprocess(fragPath));

    SNOW_ASSERT (
        success,
        std::string("ERROR::INVALID CODE INSIDE THE SHADER PIPELINE!\n") + vertPath + '\n' + fragPath
    )

    return loadedShaders.at(references.at(name));
}

const Shader& ShaderManager::load(
    const std::string name,
    const std::string& vertPath,
    const std::string& geomPath,
    const std::string& fragPath
) {
    const bool success = loadString(name, loadFile(vertPath), loadFile(geomPath), loadFilePreprocess(fragPath));

    SNOW_ASSERT (
        success,
        std::string("ERROR::INVALID CODE INSIDE THE SHADER PIPELINE!\n") + vertPath + '\n' + geomPath + '\n' + fragPath
    )

    return loadedShaders.at(references.at(name));
}

bool ShaderManager::loadString(
    const std::string  name,
    const std::string& compSrc
) {
    if (duplicateShader(name)) return true;

    const char* shaderSource = compSrc.c_str();

    GLuint computeShader = glCreateShader(GL_COMPUTE_SHADER);

    glShaderSource(computeShader, 1, &shaderSource, nullptr);
    glCompileShader(computeShader);

    int success;
    char infoLog[512];

    glGetShaderiv(computeShader, GL_COMPILE_STATUS, &success);

    if (!success) {

        glGetShaderInfoLog(computeShader, 512, nullptr, infoLog);
        Logger::error("COMPUTE-SHADER COMPILATION FAILED!\n{}", infoLog);
        return false;
    }

    const ShaderHandle shaderID = getShaderID();
    
    loadedShaders.try_emplace(shaderID);
    Shader& shader = loadedShaders.at(shaderID);

    shader.attachShader(computeShader);
    
    if (!shader.linkShaderProgram()) return false;
    references.insert({name, shaderID});

    glDeleteShader(computeShader);

    return true;
}

bool ShaderManager::loadString(
    const std::string  name,
    const std::string& vertSrc,
    const std::string& fragSrc
) {
    if (duplicateShader(name)) return true;

    const char* vertShaderSource = vertSrc.c_str();
    const char* fragShaderSource = fragSrc.c_str();

    const unsigned int vertexShader   = glCreateShader(GL_VERTEX_SHADER);
    const unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

    int success;
    char infoLog[512];

    glShaderSource(vertexShader, 1, &vertShaderSource, nullptr);
    glCompileShader(vertexShader);

    glShaderSource(fragmentShader, 1, &fragShaderSource, nullptr);
    glCompileShader(fragmentShader);

    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

    if (!success) {

        glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
        Logger::error("VERTEX-SHADER COMPILATION FAILED!\n{}", infoLog);
        return false;
    }

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);

    if (!success) {

        glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
        Logger::error("FRAGMENT-SHADER COMPILATION FAILED!\n{}", infoLog);
        return false;
    }

    const ShaderHandle shaderID = getShaderID();
    
    loadedShaders.try_emplace(shaderID);
    Shader& shader = loadedShaders.at(shaderID);
    
    shader.attachShader(vertexShader);
    shader.attachShader(fragmentShader);
    
    if (!shader.linkShaderProgram()) return false;
    references.insert({name, shaderID});

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return true;
}

bool ShaderManager::loadString(
    const std::string  name,
    const std::string& vertSrc,
    const std::string& geomSrc,
    const std::string& fragSrc
) {
    if (duplicateShader(name)) return true;

    const char* vertShaderSource   = vertSrc.c_str();
    const char* geomShaderSource = geomSrc.c_str();
    const char* fragShaderSource = fragSrc.c_str();

    const unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    const unsigned int geometryShader = glCreateShader(GL_GEOMETRY_SHADER);
    const unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

    int success;
    char infoLog[512];

    glShaderSource(vertexShader, 1, &vertShaderSource, nullptr);
    glCompileShader(vertexShader);

    glShaderSource(geometryShader, 1, &geomShaderSource, nullptr);
    glCompileShader(geometryShader);

    glShaderSource(fragmentShader, 1, &fragShaderSource, nullptr);
    glCompileShader(fragmentShader);

    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
        Logger::error("VERTEX-SHADER COMPILATION FAILED!\n{}", infoLog);
        return false;
    }

    glGetShaderiv(geometryShader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(geometryShader, 512, nullptr, infoLog);
        Logger::error("GEOMETRY-SHADER COMPILATION FAILED!\n{}", infoLog);
        return false;
    }

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
        Logger::error("FRAGMENT-SHADER COMPILATION FAILED!\n{}", infoLog);
        return false;
    }

    const ShaderHandle shaderID = getShaderID();
    
    loadedShaders.try_emplace(shaderID);
    Shader& shader = loadedShaders.at(shaderID);

    shader.attachShader(vertexShader);
    shader.attachShader(geometryShader);
    shader.attachShader(fragmentShader);

    if (!shader.linkShaderProgram()) return false;
    references.insert({name, shaderID});

    glDeleteShader(vertexShader);
    glDeleteShader(geometryShader);
    glDeleteShader(fragmentShader);

    return true;
}