#pragma once

#include "SnowEngine/renderer/renderer.h"
#include "SnowEngine/resources/resource.h"

struct EngineContext {

    Renderer& renderer;
    ResourceManager& resourceManager;
};