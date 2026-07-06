#include "SplashSystem.h"
#include "Shader.h"

SplashSystem::SplashSystem() {
    splashes_.resize(MAX_SPLASHES);
    instanceData_.resize(MAX_SPLASHES);
}

SplashSystem::~SplashSystem() {
    if (vao_) glDeleteVertexArrays(1, &vao_);
    if (vboQuad_) glDeleteBuffers(1, &vboQuad_);
    if (instanceVBO_) glDeleteBuffers(1, &instanceVBO_);
}

void SplashSystem::init() {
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

void SplashSystem::spawn(const glm::vec3& position) {
    for (auto& s : splashes_) {
        if (!s.active) {
            s.active = true;
            s.position = position;
            s.position.y = 0.0f;
            s.modCounter = 0;
            return;
        }
    }
}

void SplashSystem::update(float /*dt*/) {
    int write = 0;
    for (auto& s : splashes_) {
        if (!s.active) continue;

        s.modCounter++;

        if (s.modCounter >= ANIM_TOTAL_TICKS) {
            s.active = false;
            continue;
        }

        instanceData_[write++] = glm::vec4(s.position, static_cast<float>(s.modCounter));
    }

    activeCount_ = write;
}

void SplashSystem::uploadInstances() const {
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO_);
    glBufferSubData(GL_ARRAY_BUFFER, 0, activeCount_ * sizeof(glm::vec4), instanceData_.data());
}

void SplashSystem::draw(const Shader& shader, const glm::mat4& view, const glm::mat4& projection,
                        const glm::vec3& cameraPos) const {
    if (activeCount_ == 0) return;

    uploadInstances();
    shader.use();
    shader.setMat4("uView", view);
    shader.setMat4("uProjection", projection);
    shader.setVec3("uCameraPos", cameraPos);
    // Per-frame cell 200x100 → world aspect 2:1 (wide, low crown)
    shader.setVec2("uSplashSize", glm::vec2(0.52f, 0.26f));
    shader.setInt("uFrameCount", FRAME_COUNT);
    shader.setInt("uAnimTickSpeed", ANIM_TICK_SPEED);
    shader.setVec4("uTint", glm::vec4(0.92f, 0.97f, 1.0f, 0.95f));

    glBindVertexArray(vao_);
    glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr, activeCount_);
    glBindVertexArray(0);
}
