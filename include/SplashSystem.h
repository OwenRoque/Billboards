#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

class Shader;

struct Splash {
    glm::vec3 position{0.0f};
    int modCounter = 0;
    bool active = false;
};

class SplashSystem {
public:
    static constexpr int MAX_SPLASHES = 256;
    static constexpr int FRAME_COUNT = 5;
    static constexpr int ANIM_TICK_SPEED = 2;
    static constexpr int ANIM_TOTAL_TICKS = FRAME_COUNT * ANIM_TICK_SPEED;

    SplashSystem();
    ~SplashSystem();

    void init();
    void spawn(const glm::vec3& position);
    void update(float dt);
    void draw(const Shader& shader, const glm::mat4& view, const glm::mat4& projection,
              const glm::vec3& cameraPos) const;

private:
    GLuint vao_ = 0;
    GLuint vboQuad_ = 0;
    GLuint instanceVBO_ = 0;

    std::vector<Splash> splashes_;
    std::vector<glm::vec4> instanceData_;
    mutable int activeCount_ = 0;

    void uploadInstances() const;
};
