# Ray Tracer

A GPU-accelerated ray tracer built with **C++**, **OpenGL**, and **GLSL compute shaders**.

The project explores real-time ray tracing, GPU-based scene intersection, acceleration structures, and progressive rendering. It is a personal graphics-programming project and is being developed incrementally.

## Screenshot

![Ray Tracer running](docs/images/ray-tracer.png)

## Features

- GPU ray generation and tracing using an OpenGL compute shader
- Bounding Volume Hierarchy (BVH) acceleration for scene intersection
- Progressive sample accumulation across frames
- Sphere-based scenes with material properties including roughness, metallic, and emission
- Camera movement and mouse-controlled rotation
- Compute-shader output presented through an OpenGL framebuffer
- Shader source includes for organizing GLSL code

## Built With

- **C++20** — application and scene management
- **OpenGL** — GPU resource management and presentation
- **GLSL** — compute shader and ray-tracing implementation
- **GLFW** — window and input handling
- **GLAD** — OpenGL function loading
- **GLM** — vector and matrix mathematics
- **CMake** — build configuration

## Project Structure

The project is organized into the following main parts:

- `RayTracer/src/Core` — application, window, and camera input handling
- `RayTracer/src/Renderer` — camera data, compute renderer, and shader loading
- `RayTracer/src/RayTracer` — scene, spheres, ray-related data, and BVH
- `RayTracer/Shaders` — compute shader and included GLSL files
- `vendor` — vendored third-party dependencies

## Getting Started

### Requirements

- Windows
- CMake 3.24 or newer
- A C++20 compiler (Visual Studio 2022 with the **Desktop development with C++** workload is recommended)
- A graphics card and driver supporting **OpenGL 4.3** or newer
- Git

CMake downloads GLFW 3.4 through FetchContent during configuration. GLAD and GLM are included in the repository.

### Build and Run

1. Clone the repository:

   ```bash
   git clone https://github.com/dev118/RayTracer.git
   cd RayTracer
   ```

2. Configure the project:

   ```bash
   cmake -S . -B build
   ```

3. Build the Release configuration:

   ```bash
   cmake --build build --config Release
   ```

4. Run the executable on Windows with a Visual Studio generator:

   ```powershell
   .\build\bin\Release\RayTracer.exe
   ```

The shader files are loaded relative to the source asset directory supplied by CMake, so the executable does not need to be launched from the repository root.

## Controls

- `W / A / S / D` — move the camera forward, backward, left, and right
- `E / Q` — move the camera up and down
- `Hold left mouse button + move mouse` — rotate the camera

The window title displays the current frames per second (FPS).

## Acknowledgements

- [GLFW](https://www.glfw.org/)
- [GLAD](https://glad.dav1d.de/)
- [GLM](https://github.com/g-truc/glm)
- [OpenGL](https://www.opengl.org/)

## License

Check the repository for the applicable license and the licenses of its third-party dependencies.
