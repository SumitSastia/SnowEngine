#pragma once

#include "math/matrix.h"

struct TransformComponent {

    glm::vec3 position {0.0f};
    glm::vec3 rotation {0.0f};
    glm::vec3 scale    {1.0f};

    glm::vec3 local_position {0.0f};
    glm::vec3 local_rotation {0.0f};
    glm::vec3 local_scale    {1.0f};

    Matrix4 model;
    Matrix4 localModel;
};
