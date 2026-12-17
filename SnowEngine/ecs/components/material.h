#pragma once

#include <cstdint>
#include "SnowEngine/resources/shader_config.h"

typedef uint32_t MaterialHandle;

struct Material {
  
    MaterialHandle materialID;
    gfx::materials::TYPES type;
};