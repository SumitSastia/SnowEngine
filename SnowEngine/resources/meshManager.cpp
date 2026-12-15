#include "meshManager.h"

#include "shapes.h"

#include "utils/assert.h"
#include "utils/logger.h"

MeshManager::MeshManager() {

    quad_meshID = uploadMesh2D(shape::quad);
    cube_meshID = uploadMesh3D(shape::cube);

    cubeNorm_meshID = uploadMesh3D(shape::cubeNorm);
}

const MeshHandle MeshManager::getMeshID() {

    SNOW_ASSERT (
        lastFreeMesh < MAX_MESHES,
        "MAX_MESHES ALLOCATION REACHED!"
    )

    return lastFreeMesh++;
}

MeshHandle MeshManager::uploadMesh2D(const Mesh2D& mesh) {

    const MeshHandle meshID = getMeshID();

    gpuMeshes.try_emplace(meshID);

    MeshGPU& meshGPU = gpuMeshes.at(meshID);
    meshGPU.indicesCount = mesh.indices.size();

    // ----------------------------------------------------------- //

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

MeshHandle MeshManager::uploadMesh3D(const Mesh3D& mesh) {

    const MeshHandle meshID = getMeshID();

    gpuMeshes.try_emplace(meshID);

    MeshGPU& meshGPU = gpuMeshes.at(meshID);
    meshGPU.indicesCount = mesh.indices.size();

    // ----------------------------------------------------------- //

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

MeshHandle MeshManager::uploadMesh3D(const Mesh3DNorm& mesh) {

    const MeshHandle meshID = getMeshID();

    gpuMeshes.try_emplace(meshID);

    MeshGPU& meshGPU = gpuMeshes.at(meshID);
    meshGPU.indicesCount = mesh.indices.size();

    // ----------------------------------------------------------- //

    glBindVertexArray(meshGPU.VAO);

    glBindBuffer(GL_ARRAY_BUFFER, meshGPU.VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        mesh.vertices.size() * sizeof(Vertex3DNorm),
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
        11 * sizeof(float), 
        (void*)0
    );

    // Normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        11 * sizeof(float),
        (void*)offsetof(Vertex3DNorm, normal)
    );

    // Bitangent
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(
        2,
        3,
        GL_FLOAT,
        GL_FALSE,
        11 * sizeof(float),
        (void*)offsetof(Vertex3DNorm, tangent)
    );

    // TextureCords
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(
        3,
        2,
        GL_FLOAT,
        GL_FALSE,
        11 * sizeof(float),
        (void*)offsetof(Vertex3DNorm, textureCords)
    );

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return meshID;
}

void MeshManager::drawMesh(const MeshHandle meshID) const {
    
    const auto it = gpuMeshes.find(meshID);

    if (it == gpuMeshes.end()) {
        Logger::abort("MISSING: Mesh ID {} does not exists!", meshID);
    }

    it->second.draw();
}

const MeshGPU& MeshManager::getMesh(const MeshHandle meshID) const {
    
    const auto it = gpuMeshes.find(meshID);

    if (it == gpuMeshes.end()) {
        Logger::abort("MISSING: Mesh ID {} does not exists!", meshID);
    }

    return it->second;
}