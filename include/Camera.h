#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    glm::vec3 position{0.0f, 2.0f, 8.0f};
    glm::vec3 front{0.0f, 0.0f, -1.0f};
    glm::vec3 up{0.0f, 1.0f, 0.0f};
    glm::vec3 right{1.0f, 0.0f, 0.0f};
    glm::vec3 worldUp{0.0f, 1.0f, 0.0f};

    float yaw = -90.0f;
    float pitch = -10.0f;
    float fov = 60.0f;
    float moveSpeed = 6.0f;
    float mouseSensitivity = 0.12f;

    Camera();

    glm::mat4 viewMatrix() const;
    glm::mat4 projectionMatrix(float aspect) const;

    void processKeyboard(int direction, float deltaTime);
    void processMouse(float xoffset, float yoffset);
    void updateVectors();
};
