//
// Created by Kushal Garg on 12/11/26.
//

#ifndef ENGINECHALLENGEGRADER_INPUT_HPP
#define ENGINECHALLENGEGRADER_INPUT_HPP
#include <unordered_map>

namespace core {
    class InputState {

        //TODO: Optimise to use different arrays
        struct KeyState {
            bool held = false;
            bool was_pressed = false;
            bool was_released = false;
        };

        std::unordered_map<int, KeyState> keyState;

    public:
        void begin_frame();
        void key_down(int key);
        void key_up(int key);
        bool is_key_down(int key) const;
        bool was_key_pressed(int key) const;
        bool was_key_released(int key) const;

    };
}

#endif //ENGINECHALLENGEGRADER_INPUT_HPP
