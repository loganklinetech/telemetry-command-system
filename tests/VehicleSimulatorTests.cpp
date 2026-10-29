#include "VehicleSimulator.hpp"
#include <limits>
#include <stdexcept>
#include <gtest/gtest.h>
#include "Command.hpp"


TEST(VehicleSimulatorTest, InitialState) {
    VehicleSimulator vehicle;
    Telemetry testingMeasurement = vehicle.GenerateTelemetry();

    EXPECT_EQ(testingMeasurement.sequence_number, 1);
    EXPECT_EQ(testingMeasurement.timestamp, 0.0);
    EXPECT_EQ(testingMeasurement.altitude, 0.0);
    EXPECT_EQ(testingMeasurement.speed, 0.0);
    EXPECT_EQ(testingMeasurement.battery, 100.0);
    EXPECT_EQ(testingMeasurement.temperature, 0.0);
}

TEST(VehicleSimulatorTest, Update) {
    VehicleSimulator vehicle;
    vehicle.Update(3.0);
    Telemetry testingMeasurement = vehicle.GenerateTelemetry();

    EXPECT_EQ(testingMeasurement.sequence_number, 1);
    EXPECT_NEAR(testingMeasurement.timestamp, 3.0, 1e-6);
    EXPECT_NEAR(testingMeasurement.altitude, 6.0, 1e-6);
    EXPECT_NEAR(testingMeasurement.speed, 1.5, 1e-6);
    EXPECT_NEAR(testingMeasurement.battery, 99.7, 1e-6);
    EXPECT_NEAR(testingMeasurement.temperature, 0.15, 1e-6);
}

TEST(VehicleSimulatorTest, SequenceNumbers) {
    VehicleSimulator vehicle;
    Telemetry testingMeasurement1 = vehicle.GenerateTelemetry();
    Telemetry testingMeasurement2 = vehicle.GenerateTelemetry();
    Telemetry testingMeasurement3 = vehicle.GenerateTelemetry();

    EXPECT_EQ(testingMeasurement1.sequence_number, 1);
    EXPECT_EQ(testingMeasurement2.sequence_number, 2);
    EXPECT_EQ(testingMeasurement3.sequence_number, 3);
}

TEST(VehicleSimulatorTest, BatteryLimits) {
    VehicleSimulator vehicle;
    vehicle.Update(1500.0);
    Telemetry testingMeasurement = vehicle.GenerateTelemetry();

    EXPECT_EQ(testingMeasurement.battery, 0.0);
}

TEST(VehicleSimulatorTest, InvalidInput) {
    VehicleSimulator vehicle;

    EXPECT_THROW(vehicle.Update(-1.0), std::invalid_argument);
}

TEST(VehicleSimulatorTest, InfinityInput) {
    VehicleSimulator vehicle;

    EXPECT_THROW(vehicle.Update(std::numeric_limits<double>::infinity()), std::invalid_argument);
}

TEST(VehicleSimulatorTest, NanInput) {
    VehicleSimulator vehicle;

    EXPECT_THROW(vehicle.Update(std::numeric_limits<double>::quiet_NaN()), std::invalid_argument);
}

TEST(VehicleSimulatorTest, FractionalTimestamps) {
    VehicleSimulator vehicle;
    vehicle.Update(0.5);
    Telemetry testingMeasurement1 = vehicle.GenerateTelemetry();
    vehicle.Update(0.5);
    Telemetry testingMeasurement2 = vehicle.GenerateTelemetry();

    EXPECT_EQ(testingMeasurement1.sequence_number, 1);
    EXPECT_EQ(testingMeasurement2.sequence_number, 2);
    EXPECT_NEAR(testingMeasurement1.timestamp, 0.5, 1e-6);
    EXPECT_NEAR(testingMeasurement2.timestamp, 1.0, 1e-6);
}

TEST(VehicleSimulatorTest, TimestampWithoutUpdate) {
    VehicleSimulator vehicle;
    vehicle.Update(3.0);
    Telemetry testingMeasurement1 = vehicle.GenerateTelemetry();
    Telemetry testingMeasurement2 = vehicle.GenerateTelemetry();

    EXPECT_EQ(testingMeasurement1.sequence_number, 1);
    EXPECT_EQ(testingMeasurement2.sequence_number, 2);
    EXPECT_NEAR(testingMeasurement1.timestamp, 3.0, 1e-6);
    EXPECT_NEAR(testingMeasurement2.timestamp, 3.0, 1e-6);
}

TEST(VehicleSimulatorTest, InitialStateStopped) {
    VehicleSimulator simulator;

    EXPECT_FALSE(simulator.isRunning());
}

TEST(VehicleSimulatorTest, StartCommand) {
    VehicleSimulator simulator;
    Command command{1, CommandType::START};

    simulator.ProcessCommand(command);

    EXPECT_TRUE(simulator.isRunning());
}

TEST(VehicleSimulatorTest, StopCommand) {
    VehicleSimulator simulator;
    simulator.ProcessCommand(Command{1, CommandType::START});
    simulator.ProcessCommand(Command{2, CommandType::STOP});

    EXPECT_FALSE(simulator.isRunning());
}

TEST(VehicleSimulatorTest, ResetCommand) {
    VehicleSimulator simulator;

    simulator.ProcessCommand(Command{1, CommandType::START});
    simulator.Update(10.0);
    simulator.GenerateTelemetry();

    simulator.ProcessCommand(Command{2, CommandType::RESET});

    EXPECT_FALSE(simulator.isRunning());

    Telemetry telemetry = simulator.GenerateTelemetry();

    EXPECT_EQ(telemetry.sequence_number, 1);
    EXPECT_DOUBLE_EQ(telemetry.timestamp, 0.0);
    EXPECT_DOUBLE_EQ(telemetry.altitude, 0.0);
    EXPECT_DOUBLE_EQ(telemetry.speed, 0.0);
    EXPECT_DOUBLE_EQ(telemetry.battery, 100.0);
    EXPECT_DOUBLE_EQ(telemetry.temperature, 0.0);
}

TEST(VehicleSimulatorTest, RepeatedCommands) {
    VehicleSimulator simulator;

    simulator.ProcessCommand(Command{1, CommandType::START});
    simulator.ProcessCommand(Command{2, CommandType::START});

    EXPECT_TRUE(simulator.isRunning());

    simulator.ProcessCommand(Command{3, CommandType::STOP});
    simulator.ProcessCommand(Command{4, CommandType::STOP});

    EXPECT_FALSE(simulator.isRunning());
}