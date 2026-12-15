#pragma once

#include "SnowEngine/renderer/mesh.h"
#include "SnowEngine/renderer/meshGPU.h"

#include <unordered_map>

#define MAX_MESHES 512U

typedef uint32_t MeshHandle;

class MeshManager {

public:

    MeshManager();
    ~MeshManager() = default;

    MeshHandle uploadMesh2D(const Mesh2D& mesh);
    MeshHandle uploadMesh3D(const Mesh3D& mesh);
    MeshHandle uploadMesh3D(const Mesh3DNorm& mesh);
    
    void drawMesh(const MeshHandle meshID) const;

    const MeshGPU& getMesh(const MeshHandle meshID) const;

    MeshHandle getQuad() { return quad_meshID; }
    MeshHandle getCube() { return cube_meshID; }
    MeshHandle getCubeNorm() { return cubeNorm_meshID; }

private:

    MeshHandle quad_meshID;
    MeshHandle cube_meshID;
    MeshHandle cubeNorm_meshID;

    MeshHandle lastFreeMesh = 0U;

    std::unordered_map <MeshHandle, MeshGPU> gpuMeshes;

    const MeshHandle getMeshID();
};