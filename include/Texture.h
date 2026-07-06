#pragma once

#include <glad/glad.h>
#include <string>

class Texture {
public:
    GLuint id = 0;
    int width = 0;
    int height = 0;
    int channels = 0;

    Texture() = default;
    explicit Texture(const std::string& path, bool flipVertical = true);
    ~Texture();

    void bind(GLuint unit = 0) const;
};
