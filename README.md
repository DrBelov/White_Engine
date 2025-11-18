# White Engine

A modern, lightweight OpenGL ES 3.2 rendering engine for Wayland-based Linux systems.

## Features

- **Native Wayland Support**: Direct integration with Wayland compositor
- **OpenGL ES 3.2**: Modern graphics API with GLAD2 dynamic loader
- **Modular Architecture**: Clean separation between application, renderer, and common utilities
- **RAII Resource Management**: Automatic cleanup of graphics resources
- **Interface-Based Design**: Extensible renderer interface with factory pattern

## Architecture

```
white_engine/
├── app/         - Application layer and platform-specific implementations
├── common/      - Shared utilities (IPC, memory management, buffers)
├── renderer/    - OpenGL ES renderer with EGL/Wayland integration
├── main/        - Executable entry points
└── third_party/ - External dependencies (GLAD2, Khronos specs)
```

## Requirements

### System Dependencies

- **CMake** 3.10 or higher
- **C++17** compatible compiler (GCC/Clang)
- **Python 3** (for GLAD2 code generation)
- **Wayland development libraries**:
  ```bash
  sudo apt-get install \
    libwayland-dev \
    wayland-protocols \
    libwayland-egl-dev \
    libegl-dev
  ```

### Build-Time Code Generation

The project automatically generates code at CMake configuration time:
- **GLAD2**: OpenGL/EGL function loaders (ES 3.2, EGL 1.5)
- **Wayland Protocols**: XDG shell protocol bindings

## Building

### Quick Start

```bash
# Configure
cmake --preset x86-debug

# Build
cmake --build build-x86-debug

# Run
./build-x86-debug/main/x86-default
```

### Build Options

Configure in `CMakeLists.txt`:
- `BUILD_LEGACY` - Build legacy executables (default: ON)
- `BUILD_APPLICATIONS` - Build main applications (default: ON)
- `BUILD_UNIFIED` - Build unified test application (default: ON)
- `ENABLE_IPC` - Enable IPC functionality (default: ON)

## Project Status

**Current State**: Active development

This is a foundational rendering engine. Current features include:
- EGL context and surface management
- Basic mesh and shader system
- Scene rendering framework
- Test scenes with animated geometry

## Components

### Renderer

The renderer component (`renderer/`) provides:
- **WaylandEGLContext**: EGL display and context management
- **WaylandEGLWindow**: Native window integration
- **EGLRenderer**: Main rendering implementation
- **EGLMesh/EGLShader**: Graphics resource wrappers
- **Scene System**: Composable scene architecture

### Common

Shared utilities (`common/`) include:
- Wayland IPC helpers
- Memory management utilities
- Buffer abstractions

### Application

Platform-specific application code (`app/`) handles:
- Window lifecycle management
- Event loop integration
- Wayland client setup

## Technical Details

- **Graphics API**: OpenGL ES 3.2
- **Windowing**: Native Wayland (XDG shell protocol)
- **OpenGL Loader**: GLAD2 with runtime function loading
- **Resource Management**: RAII with smart pointers
- **Shading Language**: GLSL ES 320

## License

MIT License

## Contributing

This project is in early development. Contributions, issues, and feature requests are welcome.
