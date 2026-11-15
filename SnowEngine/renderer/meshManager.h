#pragma once

#include "mesh.h"
#include "meshGPU.h"

#include <unordered_map>

class MeshManager {

public:

    void uploadMesh(const uint32_t meshID, const Mesh& mesh);
    void drawMesh(const uint32_t meshID);

private:

    std::unordered_map <uint32_t, MeshGPU> gpuMeshes;
};