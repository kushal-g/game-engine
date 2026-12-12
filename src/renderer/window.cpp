#include <iostream>
#include "Window.hpp"
#include "platform/GLFW.hpp"

using namespace platform;

namespace renderer {
    static void on_window_resize(GLFWwindow* window, int width, int height)
    {
        glViewport(0, 0, width, height);
    }

    Window::Window(int width, int height, const std::string& title) {
        GLFW::init();
        this->glfwWindow = GLFW::createWindow(width, height, title);
        GLFW::makeContextCurrent(this->glfwWindow.get());
        GLFW::setClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    }

    bool Window::isClosed() const {
        return glfwWindowShouldClose(this->glfwWindow.get());
    }

    Window::~Window() {
        GLFW::terminate(); //TODO: Double check on this
    }
}
