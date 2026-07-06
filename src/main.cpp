#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Camera.h"
#include "Shader.h"
#include "Texture.h"
#include "RainSystem.h"
#include "SplashSystem.h"
#include "RippleSystem.h"
#include "Screenshot.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <filesystem>
#include <string>

namespace fs = std::filesystem;

static Camera camera;
static bool firstMouse = true;
static float lastX = 640.0f;
static float lastY = 360.0f;
static bool keys[1024] = {false};
static bool screenshotRequested = false;

static std::string assetPath(const std::string& relative) {
    const std::string fromBuild = std::string("assets/") + relative;
    if (fs::exists(fromBuild)) return fromBuild;
#ifdef ASSETS_DIR
    return std::string(ASSETS_DIR) + "/" + relative;
#else
    return fromBuild;
#endif
}

static std::string shaderPath(const std::string& name) {
    const std::string fromBuild = std::string("shaders/") + name;
    if (fs::exists(fromBuild)) return fromBuild;
    return std::string("../shaders/") + name;
}

static void framebufferSizeCallback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}

static void mouseCallback(GLFWwindow*, double xpos, double ypos) {
    if (firstMouse) {
        lastX = static_cast<float>(xpos);
        lastY = static_cast<float>(ypos);
        firstMouse = false;
    }
    float xoffset = static_cast<float>(xpos) - lastX;
    float yoffset = lastY - static_cast<float>(ypos);
    lastX = static_cast<float>(xpos);
    lastY = static_cast<float>(ypos);
    camera.processMouse(xoffset, yoffset);
}

static void keyCallback(GLFWwindow* window, int key, int, int action, int) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
    if (key == GLFW_KEY_F2 && action == GLFW_PRESS) {
        screenshotRequested = true;
    }
    if (key >= 0 && key < 1024) {
        if (action == GLFW_RELEASE)
            keys[key] = false;
        else
            keys[key] = true;
    }
}

static void processInput(float dt) {
    if (keys[GLFW_KEY_W]) camera.processKeyboard(0, dt);
    if (keys[GLFW_KEY_S]) camera.processKeyboard(1, dt);
    if (keys[GLFW_KEY_A]) camera.processKeyboard(2, dt);
    if (keys[GLFW_KEY_D]) camera.processKeyboard(3, dt);
    if (keys[GLFW_KEY_Q]) camera.processKeyboard(4, dt);
    if (keys[GLFW_KEY_E]) camera.processKeyboard(5, dt);
}

static void drawGround(const Shader& shader, const glm::mat4& view, const glm::mat4& projection,
                       const glm::vec3& cameraPos) {
    static GLuint vao = 0, vbo = 0, ebo = 0;
    if (!vao) {
        const float size = 120.0f;
        const float y = RainSystem::GROUND_Y;
        const float vertices[] = {
            -size, y, -size, 0.0f, 0.0f,
             size, y, -size, 8.0f, 0.0f,
             size, y,  size, 8.0f, 8.0f,
            -size, y,  size, 0.0f, 8.0f
        };
        const unsigned int indices[] = {0, 1, 2, 2, 3, 0};
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        glGenBuffers(1, &ebo);
        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
        glBindVertexArray(0);
    }

    glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(cameraPos.x, 0.0f, cameraPos.z));
    shader.use();
    shader.setMat4("uModel", model);
    shader.setMat4("uView", view);
    shader.setMat4("uProjection", projection);
    shader.setFloat("uTiling", 24.0f);
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Rain Billboards - OpenGL", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetCursorPosCallback(window, mouseCallback);
    glfwSetKeyCallback(window, keyCallback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to init GLAD\n";
        return 1;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_DEPTH_TEST);

    {
        Shader rainShader(shaderPath("billboard.vert").c_str(), shaderPath("billboard.frag").c_str());
        Shader splashShader(shaderPath("splash.vert").c_str(), shaderPath("splash.frag").c_str());
        Shader rippleShader(shaderPath("ripple.vert").c_str(), shaderPath("ripple.frag").c_str());
        Shader groundShader(shaderPath("ground.vert").c_str(), shaderPath("ground.frag").c_str());

        Texture groundTex(assetPath("textures/ground.jpg"));
        Texture rainTex(assetPath("textures/rain_drop.png"));
        Texture splashTex(assetPath("textures/splash_sheet.png"));
        Texture rippleTex(assetPath("textures/ripple.png"));

        RainSystem rain;
        SplashSystem splashes;
        RippleSystem ripples;
        rain.init();
        splashes.init();
        ripples.init();

        float lastFrame = static_cast<float>(glfwGetTime());

        while (!glfwWindowShouldClose(window)) {
            float currentFrame = static_cast<float>(glfwGetTime());
            float dt = currentFrame - lastFrame;
            lastFrame = currentFrame;
            if (dt > 0.05f) dt = 0.05f;

            processInput(dt);

            rain.update(dt, camera.position, splashes, ripples);
            splashes.update(dt);
            ripples.update(dt);

            int w, h;
            glfwGetFramebufferSize(window, &w, &h);
            float aspect = h > 0 ? static_cast<float>(w) / static_cast<float>(h) : 1.0f;
            glm::mat4 view = camera.viewMatrix();
            glm::mat4 projection = camera.projectionMatrix(aspect);

            glClearColor(0.05f, 0.07f, 0.12f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            groundTex.bind(0);
            groundShader.use();
            groundShader.setInt("uTexture", 0);
            drawGround(groundShader, view, projection, camera.position);

            glDepthMask(GL_FALSE);
            rainTex.bind(0);
            rainShader.use();
            rainShader.setInt("uTexture", 0);
            rain.draw(rainShader, view, projection, camera.position);

            splashTex.bind(0);
            splashShader.use();
            splashShader.setInt("uTexture", 0);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE);
            splashes.draw(splashShader, view, projection, camera.position);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            rippleTex.bind(0);
            rippleShader.use();
            rippleShader.setInt("uTexture", 0);
            ripples.draw(rippleShader, view, projection);
            glDepthMask(GL_TRUE);

            if (screenshotRequested) {
                saveScreenshot(window, "screenshots");
                screenshotRequested = false;
            }

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
