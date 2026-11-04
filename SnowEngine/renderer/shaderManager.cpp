#include "shaderManager.h"

#include <glad/glad.h>

#include "utils2/assert.h"
#include "utils2/logger.h"
#include "utils2/fileUtils.h"

bool ShaderManager::duplicateShader(const std::string name) {

    auto it = loadedShaders.find(name);

    if (it != loadedShaders.end()) {

        Logger::warn("'{}' SHADER ALREADY LOADED!\nLATEST-SHADER DISREGARDED", name);
        return true;
    }

    return false;
}

const Shader& ShaderManager::get(const std::string name) const {
    return loadedShaders.at(name);
}

const Shader& ShaderManager::load(
    const std::string name,
    const char* compPath
) {
    const bool success = loadString(name, loadFile(compPath));

    SNOW_ASSERT (
        success,
        std::string("ERROR::INVALID CODE INSIDE THE COMPUTE SHADER!\n") + compPath
    )

    return loadedShaders.at(name);
}

const Shader& ShaderManager::load(
    const std::string name,
    const char* vertPath,
    const char* fragPath
) {
    const bool success = loadString(name, loadFile(vertPath), loadFilePreprocess(fragPath));

    SNOW_ASSERT (
        success,
        std::string("ERROR::INVALID CODE INSIDE THE SHADER PIPELINE!\n") + vertPath + '\n' + fragPath
    )

    return loadedShaders.at(name);
}

const Shader& ShaderManager::load(
    const std::string name,
    const char* vertPath,
    const char* geomPath,
    const char* fragPath
) {
    const bool success = loadString(name, loadFile(vertPath), loadFile(geomPath), loadFilePreprocess(fragPath));

    SNOW_ASSERT (
        success,
        std::string("ERROR::INVALID CODE INSIDE THE SHADER PIPELINE!\n") + vertPath + '\n' + geomPath + '\n' + fragPath
    )

    return loadedShaders.at(name);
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

    Shader shader;
    shader.attachShader(computeShader);
    shader.linkShaderProgram();

    loadedShaders.insert({name, shader});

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

    Shader shader;
    shader.attachShader(vertexShader);
    shader.attachShader(fragmentShader);

    shader.linkShaderProgram();

    loadedShaders.insert({name, shader});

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

    Shader shader;
    shader.attachShader(vertexShader);
    shader.attachShader(geometryShader);
    shader.attachShader(fragmentShader);

    shader.linkShaderProgram();

    glDeleteShader(vertexShader);
    glDeleteShader(geometryShader);
    glDeleteShader(fragmentShader);

    loadedShaders.insert({name, shader});

    return true;
}