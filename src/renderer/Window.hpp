#ifndef GAME_ENGINE_WINDOW_HPP
#define GAME_ENGINE_WINDOW_HPP

#define GL_SILENCE_DEPRECATION

#include <string>
#include <GLFW/glfw3.h>

#include "platform/GLFW.hpp"

namespace renderer {
    class Window {
        public:
            platform::unique_GLFWwindow glfwWindow;
            Window(int width, int height, const std::string& title);
            bool isClosed() const;
           ~Window();
    };
} // Renderer

#endif //GAME_ENGINE_WINDOW_HPP
