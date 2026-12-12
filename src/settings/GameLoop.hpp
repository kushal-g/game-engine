//
// Created by Kushal Garg on 12/13/26.
//

#ifndef GAME_ENGINE_GAMELOOP_HPP
#define GAME_ENGINE_GAMELOOP_HPP

namespace settings {
    class GameLoop {
        public:
            static constexpr double FIXED_STEP = 0.01;
            static constexpr int MAX_UPDATES_PER_TICK = 10;
    };
} // settings

#endif //GAME_ENGINE_GAMELOOP_HPP
