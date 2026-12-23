cmake_minimum_required(VERSION 3.16)
project(laplace_ctrl_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(sim
    src/main.cpp
    src/system_model.cpp
)