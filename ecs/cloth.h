#pragma once

#include <vector>

#include <glm/glm.hpp>
#include <glad/glad.h>
#include <core/config.h>

struct ClothVertex {

    glm::vec3 position;
    glm::vec3 velocity;
    glm::vec2 texCords;
};

struct Constraint {

    uint a;
    uint b;
    float restLength;
};

class CPUCloth {

public:

    void init();
    void update(const float deltaTime);
    void render() const;

private:

    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint EBO = 0;

    uint indicesCount   = 0;
    uint total_vertices = 0;

    glm::vec2 grids;
    glm::vec2 clothSize;

    std::vector <ClothVertex> vertices;
    std::vector <uint> indices;

    std::vector <Constraint> constraints; 

    void setup();

    void initVertices(std::vector<ClothVertex>& vertices);
    void initIndices(std::vector<uint>& indices);

    void initConstraints();
    void solveConstraints(Constraint& constraint);

    void uploadBuffers();
};