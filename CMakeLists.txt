cmake_minimum_required(VERSION 4.3)
project(telemetry_command_system)

set(CMAKE_CXX_STANDARD 20)

add_executable(telemetry_command_system
        src/main.cpp
        src/VehicleSimulator.cpp
        include/Telemetry.hpp
        include/VehicleSimulator.hpp
        src/TelemetrySerializer.cpp
        include/TelemetrySerializer.hpp
)

target_include_directories(telemetry_command_system
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable( vehicle_simulator_tests
        tests/VehicleSimulatorTests.cpp
        src/VehicleSimulator.cpp
        src/TelemetrySerializer.cpp
        include/TelemetrySerializer.hpp
)

target_include_directories(vehicle_simulator_tests
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

enable_testing()

add_test(
        NAME VehicleSimulatorTests
        COMMAND vehicle_simulator_tests
)