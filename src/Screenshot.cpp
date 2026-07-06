#include "Screenshot.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

#include <filesystem>
#include <iostream>
#include <vector>
#include <ctime>
#include <cstring>

namespace fs = std::filesystem;

bool saveScreenshot(GLFWwindow* window, const char* directory) {
    int width = 0, height = 0;
    glfwGetFramebufferSize(window, &width, &height);
    if (width <= 0 || height <= 0) return false;

    std::vector<unsigned char> pixels(static_cast<size_t>(width * height * 3));
    glReadBuffer(GL_BACK);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

    std::vector<unsigned char> flipped(static_cast<size_t>(width * height * 3));
    for (int y = 0; y < height; ++y) {
        std::memcpy(
            flipped.data() + static_cast<size_t>(y * width * 3),
            pixels.data() + static_cast<size_t>((height - 1 - y) * width * 3),
            static_cast<size_t>(width * 3));
    }

    fs::create_directories(directory);

    std::time_t now = std::time(nullptr);
    char filename[256];
    std::snprintf(filename, sizeof(filename), "%s/screenshot_%ld.png", directory, static_cast<long>(now));

    if (!stbi_write_png(filename, width, height, 3, flipped.data(), width * 3)) {
        std::cerr << "Failed to write screenshot: " << filename << std::endl;
        return false;
    }

    std::cout << "Screenshot saved: " << filename << std::endl;
    return true;
}
