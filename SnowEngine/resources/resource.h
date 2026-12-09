#pragma once

#include "meshManager.h"
#include "shaderManager.h"
#include "materialManager.h"

class ResourceManager {

public:

    MeshManager meshManager;
    ShaderManager shaderManager;
    MaterialManager materialManager;

    bool initialize();
    void destroy();
};