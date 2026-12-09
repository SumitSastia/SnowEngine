#include "meshManager.h"

#include "shapes.h"
#include "utils/logger.h"

bool MeshManager::initialize() {

    lastFreeMesh = 0U;

    quad_meshID = uploadMesh2D(shape::quad);
    cube_meshID = uploadMesh3D(shape::cube);

    return true;
}

void MeshManager::terminate() {

    for (auto& it: gpuMeshes) {
        it.second.destroy();
    }
}

uint32_t MeshManager::uploadMesh2D(const Mesh2D& mesh) {

    MeshGPU meshGPU;

    glGenBuffers(1, &meshGPU.VBO);
    glGenBuffers(1, &meshGPU.EBO);
    glGenVertexArrays(1, &meshGPU.VAO);
    
    const uint32_t meshID = getMeshID();
    meshGPU.indicesCount = mesh.indices.size();

    gpuMeshes.emplace(meshID, meshGPU);

    // --------------------------------------- //

    glBindVertexArray(meshGPU.VAO);

    glBindBuffer(GL_ARRAY_BUFFER, meshGPU.VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        mesh.vertices.size() * sizeof(Vertex2D),
        mesh.vertices.data(),
        GL_STATIC_DRAW
    );

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, meshGPU.EBO);

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        meshGPU.indicesCount * sizeof(uint32_t),
        mesh.indices.data(),
        GL_STATIC_DRAW
    );

    // Position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,
        2,
        GL_FLOAT,
        GL_FALSE,
        4 * sizeof(float),
        (void*)0
    );

    // TextureCords
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1,
        2,
        GL_FLOAT,
        GL_FALSE,
        4 * sizeof(float),
        (void*)offsetof(Vertex2D, textureCords)
    );

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return meshID;
}

uint32_t MeshManager::uploadMesh3D(const Mesh3D& mesh) {

    MeshGPU meshGPU;

    glGenBuffers(1, &meshGPU.VBO);
    glGenBuffers(1, &meshGPU.EBO);
    glGenVertexArrays(1, &meshGPU.VAO);
    
    const uint32_t meshID = getMeshID();
    meshGPU.indicesCount = mesh.indices.size();
    
    gpuMeshes.emplace(meshID, meshGPU);

    // --------------------------------------- //

    glBindVertexArray(meshGPU.VAO);

    glBindBuffer(GL_ARRAY_BUFFER, meshGPU.VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        mesh.vertices.size() * sizeof(Vertex3D),
        mesh.vertices.data(),
        GL_STATIC_DRAW
    );

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, meshGPU.EBO);

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        meshGPU.indicesCount * sizeof(uint32_t),
        mesh.indices.data(),
        GL_STATIC_DRAW
    );

    // Position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        8 * sizeof(float), 
        (void*)0
    );

    // Normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        8 * sizeof(float),
        (void*)offsetof(Vertex3D, normal)
    );

    // TextureCords
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(
        2,
        2,
        GL_FLOAT,
        GL_FALSE,
        8 * sizeof(float),
        (void*)offsetof(Vertex3D, textureCords)
    );

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return meshID;
}

void MeshManager::drawMesh(const uint32_t meshID) const {
    
    const auto it = gpuMeshes.find(meshID);

    if (it == gpuMeshes.end()) {
        Logger::abort("MISSING: Mesh ID {} does not exists!", meshID);
    }

    it->second.draw();
}

const MeshGPU& MeshManager::getMesh(const uint32_t meshID) const {
    
    const auto it = gpuMeshes.find(meshID);

    if (it == gpuMeshes.end()) {
        Logger::abort("MISSING: Mesh ID {} does not exists!", meshID);
    }

    return it->second;
}