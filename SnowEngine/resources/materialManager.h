#pragma once

#include <cstdint>
#include <unordered_map>

#include "SnowEngine/renderer/materialData.h"

#define TEST_MATERIAL_ID 0U
#define MAX_MATERIALS 512U

typedef uint32_t MaterialHandle;

class MaterialManager {

public:

    MaterialHandle loadMaterial(MaterialData material);

    const MaterialData& get(const MaterialHandle handle) const;

private:

    MaterialHandle lastFreeMaterial = 0U;
    std::unordered_map <MaterialHandle, MaterialData> materials;
    
    const MaterialHandle getMatID();
};