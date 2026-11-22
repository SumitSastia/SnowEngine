#include "camera.h"

#include "input.h"
#include "utils/logger.h"
#include "SnowEngine/core/window.h"

#include <glm/gtc/matrix_transform.hpp>

Camera* Camera::active = nullptr;

float Camera::sensitivity = 0.1f;
bool Camera::cursorHidden = false;

Camera::Camera() {

    position  = glm::vec3(0.0f, 0.0f, 3.0f);
    direction = glm::normalize(glm::vec3(0.0f, 0.0f, -1.0f));
    
    fov = 45.0f;
    movementSpeed = 1.0f;

    nearPlane = 0.1f;
    farPlane = 100.0f;

    pitch = 0.0f;
    yaw = -90.0f;
    
    upAxis = glm::vec3(0.0f, 1.0f, 0.0f);

    rightAxis = glm::normalize(glm::cross(upAxis, direction));
    upAxis    = glm::normalize(glm::cross(direction, rightAxis));

    aspectRatio = static_cast<float>(WINDOW_W) / static_cast<float>(WINDOW_H);

    this->updateProjection();
    this->lookAt();
}

void Camera::update(const float deltaTime) {

    // Keys //
    
    if (Input::isKeyPressed(GLFW_KEY_W)) {
        active->position += active->direction * active->movementSpeed * deltaTime;
    }

    if (Input::isKeyPressed(GLFW_KEY_S)) {
        active->position -= active->direction * active->movementSpeed * deltaTime;
    }

    if (Input::isKeyPressed(GLFW_KEY_A)) {

        active->position -= glm::normalize(
            glm::cross(active->direction, active->upAxis)
        ) * active->movementSpeed * deltaTime;
    }

    if (Input::isKeyPressed(GLFW_KEY_D)) {

        active->position += glm::normalize(
            glm::cross(active->direction, active->upAxis)
        ) * active->movementSpeed * deltaTime;
    }

    if (Input::isKeyPressed(GLFW_KEY_SPACE)) {
        active->position.y += active->movementSpeed * deltaTime;
    }

    if (Input::isKeyPressed(GLFW_KEY_LEFT_CONTROL)) {
        active->position.y -= active->movementSpeed * deltaTime;
    }

    static float prevSpeed = active->movementSpeed;
    static float fastSpeed = active->movementSpeed * 2.5f;

    if (Input::isKeyPressed(GLFW_KEY_LEFT_SHIFT)) {
        active->movementSpeed = fastSpeed;
    }

    if (Input::isKeyReleased(GLFW_KEY_LEFT_SHIFT)) {
        active->movementSpeed = prevSpeed; 
    }

    if (Input::isKeyDown(GLFW_KEY_E)) {
        
        cursorHidden = !cursorHidden;
        Input::hideCursor(cursorHidden);
    }

    // Mouse //

    if (cursorHidden) {
        
        auto cursor = Input::getCursor();

        if (cursor.dx != 0.0 || cursor.dy != 0.0) {

            const float offset_x = static_cast<float>(cursor.dx)  * sensitivity;
            const float offset_y = static_cast<float>(-cursor.dy) * sensitivity;

            active->yaw = glm::mod(active->yaw + offset_x, 360.0f);

            active->pitch += offset_y;

            if (active->pitch >  89.0f) active->pitch =  89.0f;
            if (active->pitch < -89.0f) active->pitch = -89.0f;
            
            active->direction.x = cos(glm::radians(active->yaw)) * cos(glm::radians(active->pitch));
            active->direction.y = sin(glm::radians(active->pitch));
            active->direction.z = sin(glm::radians(active->yaw)) * cos(glm::radians(active->pitch));

            active->rightAxis = glm::normalize(glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), active->direction));
            active->upAxis    = glm::normalize(glm::cross(active->direction, active->rightAxis));
        }
    }
    
    active->lookAt();
}

void Camera::setActive(Camera* camera) {

    active = camera;
}

void Camera::setMovementSpeed(const float speed) {

    if (speed < 0.0f) {
        Logger::abort("CAMERA SPEED CANNOT BE NEGATIVE");
    }

    movementSpeed = speed;
}

void Camera::setPosition(const glm::vec3 position) {

    this->position = position;
}

void Camera::setDirection(const glm::vec3 direction) {

    this->direction = glm::normalize(direction);
}

void Camera::setFov(const float fov) {

    if (fov < 90.0f && fov > -90.0f) {

        this->fov = fov;
        this->updateProjection();
    }
}

void Camera::lookAt() {

    view = glm::lookAt(
        position,
        position + direction,
        upAxis
    );
}

void Camera::updateProjection() {

    projection = glm::perspective(

        glm::radians(fov),
        aspectRatio,
        nearPlane,
        farPlane
    );
}