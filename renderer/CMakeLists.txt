# Renderer component library

# Find required packages for EGL (GLAD2 will handle OpenGL loading)
find_package(PkgConfig REQUIRED)
pkg_check_modules(EGL REQUIRED egl)

if(false)
else()
    pkg_check_modules(WAYLAND_EGL REQUIRED wayland-egl)
endif()

# Renderer sources
set(RENDERER_SOURCES
    renderer_interface.hpp
    wayland_egl_context.hpp
    wayland_egl_context.cpp
    wayland_egl_window.hpp
    wayland_egl_window.cpp
    egl_renderer.hpp
    egl_renderer.cpp
    renderer_factory.hpp
    renderer_factory.cpp
    mesh.hpp
    shader.hpp
    egl_shader.hpp
    egl_shader.cpp
    egl_mesh.hpp
    egl_mesh.cpp
    scene.hpp
    test_scenes.hpp
    test_scenes.cpp
)

# Create renderer library
add_library(white-renderer STATIC ${RENDERER_SOURCES})

# Link libraries (using GLAD2 instead of system GLES2)
target_link_libraries(white-renderer
    ${EGL_LDFLAGS}
    ${WAYLAND_EGL_LDFLAGS}
    ${GLAD_LIBRARY}
    ${WHITE_COMMON_LIBRARY}
)

# Include directories
target_include_directories(white-renderer PRIVATE
    ${EGL_INCLUDE_DIRS}
    ${WAYLAND_EGL_INCLUDE_DIRS}
    ${GLAD_INCLUDE_DIR}
)

# Export library for main applications
set(WHITE_RENDERER_LIBRARY white-renderer PARENT_SCOPE)