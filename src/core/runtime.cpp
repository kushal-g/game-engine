#include "runtime.hpp"
#include <cmath>
#include <iostream>
#include <utility>

#include "../renderer/Window.hpp"
#include "../settings/GameLoop.hpp"
#include "../settings/Window.hpp"

#define TOL 1e-9
#define NEAR(a,b) std::abs(a-b) <= TOL

namespace core {
    bool Runtime::start() {
        if (running()) {
            return false;
        }

        this->lag = 0;
        is_running = true;
        return true;
    }

    bool Runtime::stop() {
        if (!running()) {
            return false;
        }
        is_running = false;
        return true;
    }

    bool Runtime::running() const {
        return is_running;
    }

    Runtime::Runtime(): is_running(false), lag(0), physics_time_step_seconds(0), max_updates_per_tick(0) {

    }

    void Runtime::tick(double elapsed_seconds) {
        if (elapsed_seconds < 0 || !std::isfinite(elapsed_seconds)) {
            throw std::invalid_argument("Elapsed Seconds can't be negative");
        }

        this->lag += elapsed_seconds;

        if (running() && this->update_cb) {

            int num_updates = 0;

            while ((physics_time_step_seconds > 0) && (this->lag > this->physics_time_step_seconds || NEAR(this->lag, this->physics_time_step_seconds))) {
                this->lag -= this->physics_time_step_seconds;
                if ((num_updates < this->max_updates_per_tick)) { //rest will be dropped
                    this->physics_update_cb(this->physics_time_step_seconds);
                    num_updates++;
                }
            }

            this->update_cb(elapsed_seconds);
        }
    }

    void Runtime::set_update_callback(std::function<void(double)> callback) {

        this->update_cb = std::move(callback);
    }

    void Runtime::set_fixed_step(double seconds, std::size_t max_updates) {

        if (running()) {
            throw std::invalid_argument("Cannot set time steps when engine is running");
        }

        if (seconds <= 0 || max_updates <= 0 || !std::isfinite(seconds)) {
            throw std::invalid_argument("seconds and max_updates_per_tick should be positive");
        }

        this->physics_time_step_seconds = seconds;
        this->max_updates_per_tick = max_updates;
    }

    void Runtime::set_fixed_update_callback(std::function<void(double)> callback) {
        this->physics_update_cb = std::move(callback);
    }
} // core
