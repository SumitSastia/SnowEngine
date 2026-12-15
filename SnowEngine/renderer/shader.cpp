#include "shader.h"

#include "utils/logger.h"
#include <glm/gtc/type_ptr.hpp>

Shader::Shader() {
    shaderProgram = glCreateProgram();
}

void Shader::use() const {
    glUseProgram(shaderProgram);
}

void Shader::attachShader(const GLuint shader) {
    glAttachShader(shaderProgram, shader);
}

bool Shader::linkShaderProgram() {

    int success;
    char infoLog[512];

    glLinkProgram(shaderProgram);
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

    if (!success) {

        glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
        Logger::error("ERROR: SHADER-PROGRAM LINKING FAILED!\n{}", infoLog);
        return false;
    }

    return true;
}

void Shader::destroy() {
    if (shaderProgram) glDeleteProgram(shaderProgram);
}

Shader::~Shader() {
    this->destroy();
}

// ------------------------------ Shader Uniform Setter ------------------------------ //

void Shader::setBool(const char* target, const bool value) const {

    glUniform1i(
        glGetUniformLocation(shaderProgram, target),
        (int)value
    );
}

void Shader::setInt(const char* target, const int &value) const {

    glUniform1i(
        glGetUniformLocation(shaderProgram, target),
        value
    );
}

void Shader::setFloat(const char* target, const float &value) const {

    glUniform1f(
        glGetUniformLocation(shaderProgram, target),
        value
    );
}

void Shader::setVec2(const char* target, const glm::vec2 &vector) const {

    glUniform2fv(
        glGetUniformLocation(shaderProgram, target),
        1,
        glm::value_ptr(vector)
    );
}

void Shader::setVec3(const char* target, const glm::vec3 &vector) const {

    glUniform3fv(
        glGetUniformLocation(shaderProgram, target),
        1,
        glm::value_ptr(vector)
    );
}

void Shader::setVec4(const char* target, const glm::vec4 &vector) const {

    glUniform4fv(
        glGetUniformLocation(shaderProgram, target),
        1,
        glm::value_ptr(vector)
    );
}

void Shader::setMat3(const char* target, const glm::mat3 &matrix) const {

    glUniformMatrix3fv(
        glGetUniformLocation(shaderProgram, target),
        1,
        GL_FALSE,
        glm::value_ptr(matrix)
    );
}

void Shader::setMat4(const char* target, const glm::mat4 &matrix) const {

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, target),
        1,
        GL_FALSE,
        glm::value_ptr(matrix)
    );
}