#include <iostream>

#include "app/x86/x86_default_application.hpp"

int main(int argc, char* argv[]) {
    try {
        // Use OpenGL EGL renderer to display the triangle
        app::X86DefaultApplication default_app(renderer::RendererType::OPENGL_EGL);
        default_app.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}