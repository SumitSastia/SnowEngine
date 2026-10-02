#include "cloth.h"
#include "core/shader.h"
#include "core/input.h"

#include <iostream>

const glm::vec3 gravity = {0.0f, -9.81f, 0.0f};

// ----------------------------------------------------------------------------------- //

void CPUCloth::init() {

    grids.x = 12;
    grids.y = 12;

    clothSize.x = 10; // pixels
    clothSize.y = 10; // pixels

    total_vertices = grids.x * grids.y;

    initVertices(vertices);
    initIndices(indices);
    initConstraints();

    indicesCount = indices.size();

    setup();
    uploadBuffers();
}

void CPUCloth::setup() {

    glCreateBuffers(1, &VBO);
    glCreateBuffers(1, &EBO);
    glCreateVertexArrays(1, &VAO);

    glVertexArrayVertexBuffer(VAO, 0, VBO, 0, sizeof(ClothVertex));

    // Position
    glEnableVertexArrayAttrib(VAO, 0);
    glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(VAO, 0, 0);

    // Velocity
    glEnableVertexArrayAttrib(VAO, 1);
    glVertexArrayAttribFormat(VAO, 1, 3, GL_FLOAT, GL_FALSE, offsetof(ClothVertex, velocity));
    glVertexArrayAttribBinding(VAO, 1, 0);

    // Texture Cords
    glEnableVertexArrayAttrib(VAO, 2);
    glVertexArrayAttribFormat(VAO, 2, 2, GL_FLOAT, GL_FALSE, offsetof(ClothVertex, texCords));
    glVertexArrayAttribBinding(VAO, 2, 0);

    glVertexArrayElementBuffer(VAO, EBO);
}

void CPUCloth::initVertices(std::vector<ClothVertex>& vertices) {

    vertices.resize(total_vertices);

    const float dx = clothSize.x / (grids.x - 1);
    const float dy = clothSize.y / (grids.y - 1);

    const float ds = 1.0f / (grids.x - 1);
    const float dt = 1.0f / (grids.y - 1);

    uint idx = 0;

    for (int y = 0; y < grids.y; y++) {
        for (int x = 0; x < grids.x; x++) {

            // Position
            glm::vec3 pos(dx * x, dy * y, 0.0f);
            vertices[idx].position = pos;

            // Velocity
            vertices[idx].velocity = glm::vec3(0.0f);

            // TexCords
            glm::vec2 tex(ds * x, dt * y);
            vertices[idx].texCords = tex;

            idx++;
        }
    }
}

void CPUCloth::initIndices(std::vector<uint>& indices) {

    for (uint y = 0; y < grids.y - 1; y++) {
        for (uint x = 0; x < grids.x - 1; x++) {

            const uint topLeft     = y * grids.x + x;
            const uint topRight    = topLeft + 1;
            const uint bottomLeft  = (y + 1) * grids.x + x;
            const uint bottomRight = bottomLeft + 1;

            // Triangle 1
            indices.push_back(topLeft);
            indices.push_back(bottomLeft);
            indices.push_back(topRight);

            // Triangle 2
            indices.push_back(topRight);
            indices.push_back(bottomLeft);
            indices.push_back(bottomRight);
        }
    }
}

void CPUCloth::initConstraints() {

    const float dx = clothSize.x / (grids.x - 1);
    const float dy = clothSize.y / (grids.y - 1);

    for (uint y = 0; y < grids.y; y++) {
        for (uint x = 0; x < grids.x; x++) {

            uint current = y * grids.x + x;

            if (x + 1 < grids.x) {
                constraints.push_back({
                    current,
                    current + 1,
                    dx
                });
            }

            if (y + 1 < grids.y) {
                constraints.push_back({
                    current,
                    current + static_cast<uint>(grids.x),
                    dy
                });
            }
        }
    }
}

void CPUCloth::solveConstraints(Constraint& constraint) {

    ClothVertex& a = vertices[constraint.a];
    ClothVertex& b = vertices[constraint.b];

    a.velocity += b.position - a.position;
    b.velocity += a.position - b.position;
}

void CPUCloth::uploadBuffers() {

    glNamedBufferData(
        VBO,
        total_vertices * sizeof(ClothVertex),
        vertices.data(),
        GL_DYNAMIC_DRAW
    );

    glNamedBufferData(
        EBO,
        indices.size() * sizeof(uint),
        indices.data(),
        GL_STATIC_DRAW
    );
}

void CPUCloth::update(const float deltaTime) {

    // CPU

    // Calculate velocities
    for (Constraint& constraint: constraints) {
        solveConstraints(constraint);
    }

    // Skip first row of vertices (static)
    for (uint y = 1; y < grids.y; y++) {
        for (uint x = 0; x < grids.x; x++) {

            ClothVertex& vertex = vertices[y * grids.x + x];

            // vertex.velocity = gravity * deltaTime;
            vertex.position += vertex.velocity * deltaTime;

            if (Input::isKeyPressed(GLFW_KEY_APOSTROPHE)) {
                vertex.position.z += 0.1f;
            }
            // std::cout << "pressing\n";
        }
    }

    // // GPU
    glNamedBufferSubData(
        VBO,
        0,
        total_vertices * sizeof(ClothVertex),
        vertices.data()
    );
}

void CPUCloth::render() const {

    const Shader shader = ShaderManager::getShader(gfx::shader::S2D_CLOTH);

    shader.use();
    shader.setMat4("model", glm::mat4(1.0f));

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indicesCount, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}