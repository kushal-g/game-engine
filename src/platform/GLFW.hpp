//
// Created by Kushal Garg on 12/13/26.
//

#ifndef GAME_ENGINE_GLFW_HPP
#define GAME_ENGINE_GLFW_HPP
#include <GLFW/glfw3.h>

namespace platform {

    struct DestroyGLFWwin{
        void operator()(GLFWwindow* ptr){
            glfwDestroyWindow(ptr);
        }
    };

    struct WindowDeleter
    {
        void operator()(GLFWwindow *window) const
        {
            glfwDestroyWindow(window);
        }
    };

    typedef std::unique_ptr<GLFWwindow, DestroyGLFWwin> unique_GLFWwindow ;

    class GLFW {
    public:
        static void init();
        static unique_GLFWwindow createWindow(int width, int height, std::string title);
        static void makeContextCurrent(GLFWwindow *window);
        static void setViewPort(int width, int height);
        static void terminate();
        static void draw(GLFWwindow *window);
        static void setClearColor(float r, float g, float b, float a);
        static void clearScreen();

    };
} // platform

#endif //GAME_ENGINE_GLFW_HPP
