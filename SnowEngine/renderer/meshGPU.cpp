#include "meshGPU.h"

#include <glad/glad.h>

void MeshGPU::draw() const {

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indicesCount, GL_UNSIGNED_INT, (void*)0);
    glBindVertexArray(0);
}

void MeshGPU::destroy() {

    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
}