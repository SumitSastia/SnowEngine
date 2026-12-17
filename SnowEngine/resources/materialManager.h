#pragma once

#include <cstdint>
#include <unordered_map>

#include "SnowEngine/renderer/materialData.h"
#include "SnowEngine/ecs/components/material.h"

#define TEST_MATERIAL_ID 0U
#define MAX_MATERIALS 512U

typedef uint32_t MaterialHandle;

class MaterialManager {

public:

    Material loadMaterial(MaterialData material);

    const MaterialPhong&   getPhong  (const MaterialHandle handle) const;
    const MaterialPBR&     getPBR    (const MaterialHandle handle) const;
    const MaterialPBR_ARM& getPBR_ARM(const MaterialHandle handle) const;

private:

    MaterialHandle lastMaterialPhong   = 0U;
    MaterialHandle lastMaterialPBR     = 0U;
    MaterialHandle lastMaterialPBR_ARM = 0U;

    std::unordered_map <MaterialHandle, MaterialPhong>   phongMaterials;
    std::unordered_map <MaterialHandle, MaterialPBR>     pbrMaterials;
    std::unordered_map <MaterialHandle, MaterialPBR_ARM> arm_pbrMaterials;
    
    // const MaterialHandle getMatID();

    const MaterialHandle getPhongID();
    const MaterialHandle getPBRID();
    const MaterialHandle getPBR_ARMID();
};