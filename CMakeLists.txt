cmake_minimum_required(VERSION 3.16)
project(RainBillboards VERSION 1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.1
)
FetchContent_MakeAvailable(glm)

find_package(OpenGL REQUIRED)

add_executable(rain_sim
    src/main.cpp
    src/Shader.cpp
    src/Texture.cpp
    src/Camera.cpp
    src/RainSystem.cpp
    src/SplashSystem.cpp
    src/RippleSystem.cpp
    src/Screenshot.cpp
    external/glad/src/glad.c
)

target_include_directories(rain_sim PRIVATE
    include
    external
    external/glad/include
    ${glm_SOURCE_DIR}
)

target_link_libraries(rain_sim PRIVATE
    glfw
    OpenGL::GL
    ${CMAKE_DL_LIBS}
)

target_compile_definitions(rain_sim PRIVATE
    ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets"
)

file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})
file(COPY shaders DESTINATION ${CMAKE_BINARY_DIR})
