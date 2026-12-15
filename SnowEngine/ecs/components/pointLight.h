#pragma once

#include <glm/glm.hpp>

#include "SnowEngine/resources/color.h"

struct PointLight {

    glm::vec3 color = colors::WHITE;

    float constant  = 0.0f;
    float linear    = 0.0f;
    float quadratic = 0.0f;
};