//
// Created by Kushal Garg on 12/13/26.
//

#include "Engine.hpp"

#include "core/runtime.hpp"
#include "renderer/Window.hpp"
#include "settings/GameLoop.hpp"
#include "settings/Window.hpp"

namespace engine {
    void Engine::start() {

        auto runtime = core::Runtime();
        auto window = std::make_unique<renderer::Window>(
                            settings::Window::WIDTH,
                            settings::Window::HEIGHT,
                            settings::Window::GAME_TITLE
                            );

        runtime.set_update_callback([&window](double seconds) {
            platform::GLFW::draw(window->glfwWindow.get());
        });

        runtime.set_fixed_step(settings::GameLoop::FIXED_STEP, settings::GameLoop::MAX_UPDATES_PER_TICK);
        runtime.set_fixed_update_callback([](double seconds) {

        });


        runtime.start();
        auto start = std::chrono::steady_clock::now();

        //initialisex
        while (runtime.running() && !window->isClosed()) {
            platform::GLFW::pollEvents();
            auto end = std::chrono::steady_clock::now();
            double deltaTime =std::chrono::duration<double>(end - start).count();
            start = end;
            runtime.tick(deltaTime);
        }
    }
} // engine