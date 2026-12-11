#include <core/input.hpp>

namespace core{
    void InputState::begin_frame() {
        for (auto &state: this->keyState) {
            state.second.was_pressed = false;
            state.second.was_released = false;
        }
    }

    void InputState::key_down(int key) {
        if (this->keyState[key].held) {
            return;
        }

        this->keyState[key].was_pressed = true;
        this->keyState[key].held = true;
    }

    void InputState::key_up(int key) {
        if (!this->keyState[key].held) {
            return;
        }

        this->keyState[key].was_released = true;
        this->keyState[key].held = false;
    }

    bool InputState::is_key_down(int key) const {
        try {
            return this->keyState.at(key).held;
        }catch (std::out_of_range &e){
            return false;
        }

    }

    bool InputState::was_key_pressed(int key) const {
        try {
            return this->keyState.at(key).was_pressed;
        }catch (std::out_of_range &e){
            return false;
        }
    }

    bool InputState::was_key_released(int key) const {
        try {
            return this->keyState.at(key).was_released;
        }catch (std::out_of_range &e){
            return false;
        }
    }
}
