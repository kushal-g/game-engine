cmake_minimum_required(VERSION 4.4)
project(Game_Engine)

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

include(GNUInstallDirs)

set(CMAKE_CXX_STANDARD 20)

add_library(engine STATIC ${ENGINE_SOURCES}
        src/core/input.hpp
        src/inputstate.cpp
        src/core/events.hpp
        src/eventqueue.cpp
        src/core/runtime.hpp)
target_include_directories(engine PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
#
#add_executable(Game_Engine main.cpp
#        src/runtime.cpp
#        src/core/runtime.hpp)
