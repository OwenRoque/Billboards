#include "RainSystem.h"
#include "SplashSystem.h"
#include "RippleSystem.h"
#include "Shader.h"

#include <cmath>
#include <random>
#include <algorithm>

namespace {
std::mt19937& rng() {
    static std::mt19937 gen{std::random_device{}()};
    return gen;
}
}

RainSystem::RainSystem() {
    droplets_.resize(MAX_DROPLETS);
    instanceData_.resize(MAX_DROPLETS);
}

RainSystem::~RainSystem() {
    if (vao_) glDeleteVertexArrays(1, &vao_);
    if (vboQuad_) glDeleteBuffers(1, &vboQuad_);
    if (instanceVBO_) glDeleteBuffers(1, &instanceVBO_);
}

void RainSystem::init() {
    const float quadVertices[] = {
        -0.5f, -0.5f, 0.0f, 0.0f,
         0.5f, -0.5f, 1.0f, 0.0f,
         0.5f,  0.5f, 1.0f, 1.0f,
        -0.5f,  0.5f, 0.0f, 1.0f
    };
    const unsigned int indices[] = {0, 1, 2, 2, 3, 0};

    GLuint ebo = 0;
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vboQuad_);
    glGenBuffers(1, &instanceVBO_);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vboQuad_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO_);
    glBufferData(GL_ARRAY_BUFFER, instanceData_.size() * sizeof(glm::vec4), nullptr, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(glm::vec4), (void*)0);
    glVertexAttribDivisor(2, 1);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glBindVertexArray(0);
    glDeleteBuffers(1, &ebo);

    glm::vec3 origin{0.0f};
    for (auto& d : droplets_) {
        resetDroplet(d, origin, true);
        d.velocityY = randomFloat(-2.0f, -6.0f);
    }
}

float RainSystem::randomFloat(float minVal, float maxVal) const {
    std::uniform_real_distribution<float> dist(minVal, maxVal);
    return dist(rng());
}

void RainSystem::resetDroplet(Droplet& d, const glm::vec3& cameraPos, bool randomHeight) {
    float angle = randomFloat(0.0f, 6.2831853f);
    float radius = randomFloat(0.0f, FOLLOW_RADIUS);
    d.position.x = cameraPos.x + std::cos(angle) * radius;
    d.position.z = cameraPos.z + std::sin(angle) * radius;
    d.position.y = randomHeight
        ? cameraPos.y + randomFloat(RESET_HEIGHT_MIN, RESET_HEIGHT_MAX)
        : cameraPos.y + RESET_HEIGHT_MAX;
    d.width = randomFloat(0.010f, 0.018f);
    d.height = randomFloat(0.40f, 0.65f);
    d.velocityY = randomFloat(-1.0f, -4.0f);
}

void RainSystem::update(float dt, const glm::vec3& cameraPos, SplashSystem& splashes, RippleSystem& ripples) {
    for (auto& d : droplets_) {
        // Physics: acceleration from gravity, velocity integration, air friction
        const float acceleration = GRAVITY;
        d.velocityY += acceleration * dt;
        d.velocityY *= std::exp(-AIR_FRICTION * dt);
        d.position.y += d.velocityY * dt;

        glm::vec2 offset{d.position.x - cameraPos.x, d.position.z - cameraPos.z};
        float distSq = offset.x * offset.x + offset.y * offset.y;
        float radiusSq = FOLLOW_RADIUS * FOLLOW_RADIUS;
        if (distSq > radiusSq) {
            float dist = std::sqrt(distSq);
            float scale = FOLLOW_RADIUS / dist;
            d.position.x = cameraPos.x + offset.x * scale * 0.98f;
            d.position.z = cameraPos.z + offset.y * scale * 0.98f;
        }

        if (d.position.y <= GROUND_Y) {
            glm::vec3 impact{d.position.x, GROUND_Y, d.position.z};
            splashes.spawn(impact);
            ripples.spawn(impact);
            resetDroplet(d, cameraPos, true);
        }
    }

    for (size_t i = 0; i < droplets_.size(); ++i) {
        instanceData_[i] = glm::vec4(droplets_[i].position, droplets_[i].width);
    }
}

void RainSystem::uploadInstances() const {
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO_);
    glBufferSubData(GL_ARRAY_BUFFER, 0, instanceData_.size() * sizeof(glm::vec4), instanceData_.data());
}

void RainSystem::draw(const Shader& shader, const glm::mat4& view, const glm::mat4& projection,
                      const glm::vec3& cameraPos) const {
    uploadInstances();
    shader.use();
    shader.setMat4("uView", view);
    shader.setMat4("uProjection", projection);
    shader.setVec3("uCameraPos", cameraPos);
    shader.setFloat("uHeightScale", 28.0f);
    shader.setVec4("uTint", glm::vec4(1.0f));

    glBindVertexArray(vao_);
    glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr, static_cast<GLsizei>(droplets_.size()));
    glBindVertexArray(0);
}
