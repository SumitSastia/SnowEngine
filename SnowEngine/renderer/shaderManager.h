#pragma once

#include <string>
#include <unordered_map>

#include "shader.h"

class ShaderManager {

public:

    static bool initShaders();
    static void terminate();

    static const Shader& get(const std::string name);

    //-------------------------------------------------//

    static const Shader& load(
        const std::string name,
        const std::string& compPath
    );

    static const Shader& load(
        const std::string name,
        const std::string& vertPath,
        const std::string& fragPath
    );

    static const Shader& load(
        const std::string name,
        const std::string& vertPath,
        const std::string& geomPath,
        const std::string& fragPath
    );

    //-------------------------------------------------//

    static bool loadString(
        const std::string  name,
        const std::string& compSrc
    );

    static bool loadString(
        const std::string  name,
        const std::string& vertSrc,
        const std::string& fragSrc
    );

    static bool loadString(
        const std::string  name,
        const std::string& vertSrc,
        const std::string& geomSrc,
        const std::string& fragSrc
    );

private:

    static std::unordered_map <std::string, Shader> loadedShaders;

    static bool duplicateShader(const std::string name);
};