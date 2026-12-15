#pragma once

#include <string>
#include <unordered_map>

#include "SnowEngine/renderer/shader.h"

#define MAX_SHADERS 256U

typedef uint32_t ShaderHandle;

class ShaderManager {

public:

    ShaderManager();
    ~ShaderManager() = default;

    ShaderHandle getHandle(const std::string name) const;

    const Shader& get(const std::string name) const;
    const Shader& get(const ShaderHandle shaderID) const;

    //-------------------------------------------------//

    const Shader& load(
        const std::string name,
        const std::string& compPath
    );

    const Shader& load(
        const std::string name,
        const std::string& vertPath,
        const std::string& fragPath
    );

    const Shader& load(
        const std::string name,
        const std::string& vertPath,
        const std::string& geomPath,
        const std::string& fragPath
    );

    //-------------------------------------------------//

    bool loadString(
        const std::string  name,
        const std::string& compSrc
    );

    bool loadString(
        const std::string  name,
        const std::string& vertSrc,
        const std::string& fragSrc
    );

    bool loadString(
        const std::string  name,
        const std::string& vertSrc,
        const std::string& geomSrc,
        const std::string& fragSrc
    );

private:

    ShaderHandle lastShaderID = 1U;

    std::unordered_map <ShaderHandle, Shader> loadedShaders;
    std::unordered_map <std::string, ShaderHandle> references;

    bool duplicateShader(const std::string name);

    const ShaderHandle getShaderID();
};