cmake_minimum_required(VERSION 4.4)
project(Game_Engine)

file(GLOB_RECURSE CPP_ENGINE_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
file(GLOB_RECURSE HPP_ENGINE_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
)

include(GNUInstallDirs)

set(CMAKE_CXX_STANDARD 20)

#Make engine libraries
add_library(engine STATIC
        ${CPP_ENGINE_SOURCES}
        ${HPP_ENGINE_SOURCES}
)
target_include_directories(engine PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

#Link external libraries
#GLFW
find_package(OpenGL REQUIRED)
target_link_libraries(engine PUBLIC OpenGL::GL)

find_package(glfw3 CONFIG REQUIRED)
target_link_libraries(engine PUBLIC glfw)

#Make executable
add_executable(game main.cpp)
target_link_libraries(game PUBLIC engine)
