#pragma once

#include <glm/glm.hpp>

class Shader {

public:

    Shader(): shaderProgram(0U) {}

    void use() const;
    void destroy();

    void attachShader(const unsigned int shader);
    bool linkShaderProgram();

    // ------------------------------ Shader Uniform Setter ------------------------------ //

    void setBool (const char* target, const bool   value) const;
    void setInt  (const char* target, const int&   value) const;
    void setFloat(const char* target, const float& value) const;
    void setVec2 (const char* target, const glm::vec2& vector) const;
    void setVec3 (const char* target, const glm::vec3& vector) const;
    void setVec4 (const char* target, const glm::vec4& vector) const;
    void setMat3 (const char* target, const glm::mat3& matrix) const;
    void setMat4 (const char* target, const glm::mat4& matrix) const;

    // void setPointLight      (const std::string& target, const lights::PointLight&       pl) const;
    // void setPointLight      (const uint32_t&    target, const lights::PointLight&       pl) const;
    // void setSpotLight       (const std::string& target, const lights::SpotLight&        sl) const;
    // void setDirectionalLight(const std::string& target, const lights::DirectionalLight& dl) const;

private:
    unsigned int shaderProgram;
};