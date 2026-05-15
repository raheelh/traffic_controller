
cmake_minimum_required(VERSION 3.10)

project(RTOS_Traffic_Controller C)

set(CMAKE_C_STANDARD 11)

add_executable(rtos_traffic_controller
    src/main.c
)

target_include_directories(rtos_traffic_controller PRIVATE include)
