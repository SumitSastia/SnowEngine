#pragma once

#include <string>
#include <unordered_map>

#include "shader.h"

class ShaderManager {

public:

    const Shader& get(const std::string name) const;

    //-------------------------------------------------//

    const Shader& load(
        const std::string name,
        const char* compPath
    );

    const Shader& load(
        const std::string name,
        const char* vertPath,
        const char* fragPath
    );

    const Shader& load(
        const std::string name,
        const char* vertPath,
        const char* geomPath,
        const char* fragPath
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