//
// Created by Kushal Garg on 12/13/26.
//


#include <iostream>
#include "GLFW.hpp"

namespace platform {

    void GLFW::init() {
        glfwInit();
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    }

    unique_GLFWwindow GLFW::createWindow(int width, int height, std::string title) {
        GLFWwindow *window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);

        //TODO: Maybe expose as onError callback?
        if (window == nullptr)
        {
            std::cout << "Failed to create GLFW window" << std::endl;
            glfwTerminate();
        }

        glfwMakeContextCurrent(window);

        glfwSetFramebufferSizeCallback(window, [](GLFWwindow* window, int width, int height)
        {
            glViewport(0, 0, width, height);
        });

        return unique_GLFWwindow{window};
    }

    void GLFW::makeContextCurrent(GLFWwindow *window) {
        glfwMakeContextCurrent(window);
    }

    void GLFW::setViewPort(int width, int height) {
        glViewport(0,0,width, height);
    }

    void GLFW::terminate() {
        glfwTerminate();
    }

    void GLFW::draw(GLFWwindow *window) {
        GLFW::clearScreen();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    void GLFW::setClearColor(float r, float g, float b, float a) {
        glClearColor(r, g, b, a);
    }

    void GLFW::clearScreen() {
        glClear(GL_COLOR_BUFFER_BIT);
    }

} // platform