#include "renderer.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

bool Renderer::init() {

}

void Renderer::clear() {

    glClearColor(0.006f, 0.006f, 0.006f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::render() {

}

void Renderer::terminate() {

}