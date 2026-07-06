#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

class Shader;
class SplashSystem;
class RippleSystem;

struct Droplet {
    glm::vec3 position;
    float velocityY = 0.0f;
    float width = 0.04f;
    float height = 0.18f;
};

class RainSystem {
public:
    static constexpr int MAX_DROPLETS = 4000;
    static constexpr float GRAVITY = -18.0f;
    static constexpr float AIR_FRICTION = 1.8f;
    static constexpr float GROUND_Y = 0.0f;
    static constexpr float RESET_HEIGHT_MIN = 14.0f;
    static constexpr float RESET_HEIGHT_MAX = 22.0f;
    static constexpr float FOLLOW_RADIUS = 18.0f;

    RainSystem();
    ~RainSystem();

    void init();
    void update(float dt, const glm::vec3& cameraPos, SplashSystem& splashes, RippleSystem& ripples);
    void draw(const Shader& shader, const glm::mat4& view, const glm::mat4& projection,
              const glm::vec3& cameraPos) const;

private:
    GLuint vao_ = 0;
    GLuint vboQuad_ = 0;
    GLuint instanceVBO_ = 0;

    std::vector<Droplet> droplets_;
    std::vector<glm::vec4> instanceData_;

    void resetDroplet(Droplet& d, const glm::vec3& cameraPos, bool randomHeight = true);
    void uploadInstances() const;
    float randomFloat(float minVal, float maxVal) const;
};
