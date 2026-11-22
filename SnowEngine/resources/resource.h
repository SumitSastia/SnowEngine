#pragma once

#include "meshManager.h"
#include "shaderManager.h"

class ResourceManager {

public:

    MeshManager meshManager;
    ShaderManager shaderManager;

    bool initialize();
    void destroy();
};