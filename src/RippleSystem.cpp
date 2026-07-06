#include "RippleSystem.h"
#include "Shader.h"

#include <algorithm>

RippleSystem::RippleSystem() {
    ripples_.resize(MAX_RIPPLES);
    instanceData_.resize(MAX_RIPPLES);
}

RippleSystem::~RippleSystem() {
    if (vao_) glDeleteVertexArrays(1, &vao_);
    if (vboQuad_) glDeleteBuffers(1, &vboQuad_);
    if (instanceVBO_) glDeleteBuffers(1, &instanceVBO_);
}

void RippleSystem::init() {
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
}

void RippleSystem::spawn(const glm::vec3& position) {
    for (auto& r : ripples_) {
        if (!r.active) {
            r.active = true;
            r.position = position;
            r.lifetime = 0.0f;
            r.maxLifetime = 0.6f;
            r.startScale = 0.12f;
            r.endScale = 1.1f;
            return;
        }
    }
}

void RippleSystem::update(float dt) {
    int write = 0;
    for (auto& r : ripples_) {
        if (!r.active) continue;

        r.lifetime += dt;
        float t = std::clamp(r.lifetime / r.maxLifetime, 0.0f, 1.0f);
        float scale = r.startScale + (r.endScale - r.startScale) * t;

        if (r.lifetime >= r.maxLifetime) {
            r.active = false;
            continue;
        }

        instanceData_[write++] = glm::vec4(r.position, scale);
    }

    activeCount_ = write;
}

void RippleSystem::uploadInstances() const {
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO_);
    glBufferSubData(GL_ARRAY_BUFFER, 0, activeCount_ * sizeof(glm::vec4), instanceData_.data());
}

void RippleSystem::draw(const Shader& shader, const glm::mat4& view, const glm::mat4& projection) const {
    if (activeCount_ == 0) return;

    uploadInstances();
    shader.use();
    shader.setMat4("uView", view);
    shader.setMat4("uProjection", projection);
    shader.setVec4("uTint", glm::vec4(0.7f, 0.85f, 1.0f, 0.6f));

    glBindVertexArray(vao_);
    glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr, activeCount_);
    glBindVertexArray(0);
}
