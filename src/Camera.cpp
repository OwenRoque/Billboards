#include "Camera.h"

#include <algorithm>

Camera::Camera() { updateVectors(); }

glm::mat4 Camera::viewMatrix() const {
    return glm::lookAt(position, position + front, up);
}

glm::mat4 Camera::projectionMatrix(float aspect) const {
    return glm::perspective(glm::radians(fov), aspect, 0.1f, 200.0f);
}

void Camera::processKeyboard(int direction, float deltaTime) {
    float velocity = moveSpeed * deltaTime;
    if (direction == 0) position += front * velocity;
    if (direction == 1) position -= front * velocity;
    if (direction == 2) position -= right * velocity;
    if (direction == 3) position += right * velocity;
    if (direction == 4) position += worldUp * velocity;
    if (direction == 5) position -= worldUp * velocity;
}

void Camera::processMouse(float xoffset, float yoffset) {
    xoffset *= mouseSensitivity;
    yoffset *= mouseSensitivity;

    yaw += xoffset;
    pitch += yoffset;
    pitch = std::clamp(pitch, -89.0f, 89.0f);
    updateVectors();
}

void Camera::updateVectors() {
    glm::vec3 dir;
    dir.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    dir.y = sin(glm::radians(pitch));
    dir.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(dir);
    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}
