#include "VehicleSimulator.hpp"
#include <cassert>
#include <iostream>
#include <cmath>
#include <limits>
#include <stdexcept>

void TestInitialState();
void TestUpdate();
void TestSequenceNumbers();
void TestBatteryLimits();
void TestInvalidInput();
void TestInfinityInput();
void TestNanInput();
void TestFractionalTimestamps();
void TestTimestampWithoutUpdate();

int main() {
    TestInitialState();
    TestUpdate();
    TestSequenceNumbers();
    TestBatteryLimits();
    TestInvalidInput();
    TestInfinityInput();
    TestNanInput();
    TestFractionalTimestamps();
    TestTimestampWithoutUpdate();
    return 0;
}

void TestInitialState() {
    VehicleSimulator vehicle;
    Telemetry testingMeasurement = vehicle.GenerateTelemetry();
    assert(testingMeasurement.battery == 100.0);
    assert(testingMeasurement.speed == 0.0);
    assert(testingMeasurement.altitude == 0.0);
    assert(testingMeasurement.temperature == 0.0);
    assert(testingMeasurement.sequence_number == 1);
    std::cout << "PASSED - initial state test" << '\n';
}

void TestUpdate() {
    VehicleSimulator vehicle;
    vehicle.Update(3.0);
    Telemetry testingMeasurement = vehicle.GenerateTelemetry();
    assert(std::abs(testingMeasurement.altitude - 6.0) < 1e-6);
    assert(std::abs(testingMeasurement.speed - 1.5) < 1e-6);
    assert(std::abs(testingMeasurement.battery - 99.7) < 1e-6);
    assert(std::abs(testingMeasurement.temperature - 0.15) < 1e-6);
    assert(testingMeasurement.sequence_number == 1);
    std::cout << "PASSED - update test" << '\n';
}

void TestSequenceNumbers() {
    VehicleSimulator vehicle;
    Telemetry testingMeasurement1 = vehicle.GenerateTelemetry();
    Telemetry testingMeasurement2 = vehicle.GenerateTelemetry();
    Telemetry testingMeasurement3 = vehicle.GenerateTelemetry();
    assert(testingMeasurement1.sequence_number == 1);
    assert(testingMeasurement2.sequence_number == 2);
    assert(testingMeasurement3.sequence_number == 3);
    std::cout << "PASSED - sequence number test" << '\n';
}

void TestBatteryLimits() {
    VehicleSimulator vehicle;
    vehicle.Update(1500.0);
    Telemetry testingMeasurement = vehicle.GenerateTelemetry();
    assert(testingMeasurement.battery == 0.0);
    std::cout << "PASSED - battery limits test" << '\n';
}

void TestInvalidInput() {
    VehicleSimulator vehicle;
    bool exception_thrown = false;
    try {
        vehicle.Update(-1.0);
    } catch(const std::invalid_argument&) {
        exception_thrown = true;
    }
    assert(exception_thrown);
    std::cout << "PASSED - invalid input test" << '\n';
}

void TestInfinityInput() {
    VehicleSimulator vehicle;
    bool exception_thrown = false;
    try {
        vehicle.Update(std::numeric_limits<double>::infinity());
    } catch(const std::invalid_argument&) {
        exception_thrown = true;
    }
    assert(exception_thrown);
    std::cout << "PASSED - infinity input test" << '\n';
}

void TestNanInput() {
    VehicleSimulator vehicle;
    bool exception_thrown = false;
    try {
        vehicle.Update(std::numeric_limits<double>::quiet_NaN());
    } catch(const std::invalid_argument&) {
        exception_thrown = true;
    }
    assert(exception_thrown);
    std::cout << "PASSED - nan input test" << '\n';
}

void TestFractionalTimestamps() {
    VehicleSimulator vehicle;
    vehicle.Update(0.5);
    Telemetry testingMeasurement1 = vehicle.GenerateTelemetry();
    vehicle.Update(0.5);
    Telemetry testingMeasurement2 = vehicle.GenerateTelemetry();
    assert(std::abs(testingMeasurement1.timestamp - 0.5) < 1e-6);
    assert(std::abs(testingMeasurement2.timestamp - 1.0) < 1e-6);
    assert(testingMeasurement1.sequence_number == 1);
    assert(testingMeasurement2.sequence_number == 2);
    std::cout << "PASSED - fractional timestamp test" << '\n';
}

void TestTimestampWithoutUpdate() {
    VehicleSimulator vehicle;
    vehicle.Update(3.0);
    Telemetry testingMeasurement1 = vehicle.GenerateTelemetry();
    Telemetry testingMeasurement2 = vehicle.GenerateTelemetry();
    assert(std::abs(testingMeasurement1.timestamp - 3.0) < 1e-6);
    assert(std::abs(testingMeasurement2.timestamp - 3.0) < 1e-6);
    assert(testingMeasurement1.sequence_number == 1);
    assert(testingMeasurement2.sequence_number == 2);
    std::cout << "PASSED - update timestamp test" << '\n';
}
