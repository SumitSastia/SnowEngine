#pragma once

#include "meshManager.h"
#include "shaderManager.h"
#include "materialManager.h"
#include "textureManager.h"

class ResourceManager {

public:

    ResourceManager();
    ~ResourceManager() = default;

    MeshManager meshManager;
    ShaderManager shaderManager;
    MaterialManager materialManager;
    TextureManager textureManager;
};