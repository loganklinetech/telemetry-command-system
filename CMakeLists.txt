cmake_minimum_required(VERSION 4.3)
project(telemetry_command_system)

set(CMAKE_CXX_STANDARD 20)

add_executable(telemetry_command_system src/main.cpp include/Telemetry.hpp)

target_include_directories(telemetry_command_system
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)