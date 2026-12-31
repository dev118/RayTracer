cmake_minimum_required(VERSION 3.24)

project(RayTracer LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(glfw)

find_package(OpenGL REQUIRED)

set(RAYTRACER_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/RayTracer")

add_executable(RayTracer
    RayTracer/src/main.cpp
    RayTracer/src/Core/Application.cpp
    RayTracer/src/Core/CameraController.cpp
    RayTracer/src/Core/Window.cpp
    RayTracer/src/Renderer/Camera.cpp
    RayTracer/src/Renderer/ComputeRenderer.cpp
    RayTracer/src/Renderer/Shader.cpp
    RayTracer/src/RayTracer/Scene.cpp
    RayTracer/src/RayTracer/bvh.cpp
    RayTracer/src/RayTracer/color.cpp
    RayTracer/src/RayTracer/sphere.cpp
    vendor/GLAD/src/gl.c
)

target_include_directories(RayTracer PRIVATE
    vendor/GLAD/include
    vendor/glm
)

target_compile_definitions(RayTracer PRIVATE GLFW_INCLUDE_NONE)

target_link_libraries(RayTracer PRIVATE
    glfw
    OpenGL::GL
)

target_compile_definitions(RayTracer PRIVATE
    RAYTRACER_ASSET_DIR="${RAYTRACER_SOURCE_DIR}"
)

set_target_properties(RayTracer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    VS_DEBUGGER_WORKING_DIRECTORY "${RAYTRACER_SOURCE_DIR}"
)

if(MSVC)
    target_compile_options(RayTracer PRIVATE /W4 /permissive-)
else()
    target_compile_options(RayTracer PRIVATE -Wall -Wextra -Wpedantic)
endif()
