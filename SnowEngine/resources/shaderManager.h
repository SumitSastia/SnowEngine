#pragma once

#include <string>
#include <unordered_map>

#include "SnowEngine/renderer/shader.h"

class ShaderManager {

public:

    bool initShaders();
    void terminate();

    uint32_t getID(const std::string name) const;

    const Shader& get(const std::string name) const;
    const Shader& get(const uint32_t shaderID) const;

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

    uint32_t lastShaderID = 0U;

    std::unordered_map <uint32_t, Shader> loadedShaders;
    std::unordered_map <std::string, uint32_t> references;

    bool duplicateShader(const std::string name);

    const uint32_t getNextID() { return lastShaderID++; }
};