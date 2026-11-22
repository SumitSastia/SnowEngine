#pragma once

#include <string>
#include <unordered_map>

#include "SnowEngine/renderer/shader.h"

class ShaderManager {

public:

    bool initShaders();
    void terminate();

    const Shader& get(const std::string name);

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

    std::unordered_map <std::string, Shader> loadedShaders;

    bool duplicateShader(const std::string name);
};