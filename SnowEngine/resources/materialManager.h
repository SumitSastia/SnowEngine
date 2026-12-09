#pragma once

#include <cstdint>
#include <unordered_map>

#include "SnowEngine/renderer/material.h"

#define TEST_MATERIAL_ID 0U

class MaterialManager {

public:

    bool initialize();
    void terminate();

    uint32_t loadMaterial(const Material& material);

    const Material& get(const uint32_t materialID) const;

private:

    uint32_t lastFreeMaterial = 0U;
    std::unordered_map <uint32_t, Material> materials;
    
    const uint32_t getID() { return lastFreeMaterial++; }
};