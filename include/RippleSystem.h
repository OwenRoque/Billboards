#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

class Shader;

struct Ripple {
    glm::vec3 position{0.0f};
    float lifetime = 0.0f;
    float maxLifetime = 0.6f;
    float startScale = 0.15f;
    float endScale = 1.2f;
    bool active = false;
};

class RippleSystem {
public:
    static constexpr int MAX_RIPPLES = 200;

    RippleSystem();
    ~RippleSystem();

    void init();
    void spawn(const glm::vec3& position);
    void update(float dt);
    void draw(const Shader& shader, const glm::mat4& view, const glm::mat4& projection) const;

private:
    GLuint vao_ = 0;
    GLuint vboQuad_ = 0;
    GLuint instanceVBO_ = 0;

    std::vector<Ripple> ripples_;
    std::vector<glm::vec4> instanceData_;
    mutable int activeCount_ = 0;

    void uploadInstances() const;
};
