#pragma once

#include <glm/glm.hpp>

class Camera {

public:

    Camera();
    
    void setFov(const float fov);
    void setMovementSpeed(const float speed);
    
    void setPosition(const glm::vec3 position);
    void setDirection(const glm::vec3 direction);
    
    static void update(const float deltaTime);
    static void setActive(Camera* camera);

    static const glm::vec3 getPosition()   { return active->position; }
    static const glm::mat4 getProjection() { return active->projection; }
    static const glm::mat4 getView()       { return active->view; }

    static const float getNearPlane() { return active->nearPlane; }
    static const float getFarPlane()  { return active->farPlane; }

    static const float getPitch() { return active->pitch; }
    static const float getYaw()   { return active->yaw; }

private:

    static Camera* active;

    static float sensitivity;
    static bool cursorHidden;

    glm::mat4 projection;
    glm::mat4 view;

    glm::vec3 position;
    glm::vec3 direction;

    glm::vec3 rightAxis;
    glm::vec3 upAxis;

    float nearPlane;
    float farPlane;

    float pitch;
    float yaw;

    float fov;
    float aspectRatio;

    float movementSpeed;

    void lookAt();
    void updateProjection();
};