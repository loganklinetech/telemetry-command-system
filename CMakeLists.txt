cmake_minimum_required(VERSION 4.3)
project(telemetry_command_system)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)

FetchContent_MakeAvailable(googletest)

add_executable(telemetry_command_system
        src/main.cpp
        src/VehicleSimulator.cpp
        src/TelemetrySerializer.cpp
        include/Telemetry.hpp
        include/VehicleSimulator.hpp
        include/TelemetrySerializer.hpp
        src/SocketHandle.cpp
        src/VehicleClient.cpp
        include/VehicleClient.hpp
        include/Command.hpp
        src/CommandSerializer.cpp
        include/CommandSerializer.hpp
        src/AcknowledgmentSerializer.cpp
        include/AcknowledgmentSerializer.hpp
        include/MessageHeader.hpp
        src/MessageHeaderSerializer.cpp
        include/MessageHeaderSerializer.hpp
)

target_include_directories(telemetry_command_system
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(vehicle_simulator_tests
        tests/VehicleSimulatorTests.cpp
        tests/TelemetrySerializerTests.cpp
        tests/SocketHandleTests.cpp
        tests/CommandSerializerTests.cpp
        tests/VehicleClientTests.cpp

        src/VehicleSimulator.cpp
        src/TelemetrySerializer.cpp
        src/SocketHandle.cpp
        src/CommandSerializer.cpp
        src/VehicleClient.cpp
        tests/VehicleClientTests.cpp
        src/AcknowledgmentSerializer.cpp
        include/AcknowledgmentSerializer.hpp
        tests/AcknowledgmentSerializerTests.cpp
        include/MessageHeader.hpp
        src/MessageHeaderSerializer.cpp
        include/MessageHeaderSerializer.hpp
)
target_include_directories(vehicle_simulator_tests
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(vehicle_simulator_tests
        PRIVATE
        GTest::gtest_main
)

enable_testing()

add_test(
        NAME VehicleSimulatorTests
        COMMAND vehicle_simulator_tests
)

add_executable(ground_station
        src/GroundStationMain.cpp
        src/GroundStationServer.cpp
        src/SocketHandle.cpp
        src/TelemetrySerializer.cpp
        include/Command.hpp
        src/CommandSerializer.cpp
        include/CommandSerializer.hpp
        src/AcknowledgmentSerializer.cpp
        include/AcknowledgmentSerializer.hpp
        include/MessageHeader.hpp
        src/MessageHeaderSerializer.cpp
        include/MessageHeaderSerializer.hpp
)

target_include_directories(ground_station
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)