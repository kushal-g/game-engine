//
// Created by Kushal Garg on 12/8/26.
//

#ifndef GAME_ENGINE_RUNTIME_H
#define GAME_ENGINE_RUNTIME_H
#include <functional>

namespace core {
    class Runtime {
        bool is_running;
        std::function<void(double)> update_cb = [](double s){};
        double lag;
        double physics_time_step_seconds;
        size_t max_updates_per_tick;
        std::function<void(double)> physics_update_cb = [](double s){};


    public:
        bool start();
        bool stop();
        bool running() const;

        //render
        void set_update_callback(std::function<void(double)> callback);
        void tick(double elapsed_seconds);

        //physics
        void set_fixed_step(double seconds, std::size_t max_updates_per_tick);
        void set_fixed_update_callback(std::function<void(double)> callback);


        Runtime();
    };
} // core

#endif //GAME_ENGINE_RUNTIME_H
