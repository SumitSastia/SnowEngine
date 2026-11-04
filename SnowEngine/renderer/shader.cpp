#include "shader.h"

#include "utils2/assert.h"
#include "utils2/fileUtils.h"

#include <glad/glad.h>

void Shader::use() const {
    glUseProgram(shaderProgram);
}

void Shader::destroy() {
    glDeleteProgram(shaderProgram);
}

void Shader::attachShader(const unsigned int shader) {

    if (!shaderProgram) {
        shaderProgram = glCreateProgram();
    }

    glAttachShader(shaderProgram, shader);
}

bool Shader::linkShaderProgram() {

    int success;
    char infoLog[512];

    glLinkProgram(shaderProgram);
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

    if (!success) {

        glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
        std::cerr << "ERROR: SHADER-PROGRAM LINKING FAILED!\n" << infoLog << std::endl;
        return false;
    }

    return true;
}