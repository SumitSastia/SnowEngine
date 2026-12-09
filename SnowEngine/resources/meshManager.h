#pragma once

#include "SnowEngine/renderer/mesh.h"
#include "SnowEngine/renderer/meshGPU.h"

#include <unordered_map>

class MeshManager {

public:

    bool initialize();
    void terminate();

    uint32_t uploadMesh2D(const Mesh2D& mesh);
    uint32_t uploadMesh3D(const Mesh3D& mesh);
    
    void drawMesh(const uint32_t meshID) const;

    const MeshGPU& getMesh(const uint32_t meshID) const;

    uint32_t getQuad() { return quad_meshID; }
    uint32_t getCube() { return cube_meshID; }

private:

    uint32_t quad_meshID;
    uint32_t cube_meshID;

    uint32_t lastFreeMesh;

    std::unordered_map <uint32_t, MeshGPU> gpuMeshes;

    uint32_t getMeshID() { return lastFreeMesh++; }
};