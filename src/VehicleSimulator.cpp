//
// Created by Logan Kline on 10/9/26.
//

#include "VehicleSimulator.hpp"

#include <cmath>
#include <stdexcept>
#include <algorithm>

VehicleSimulator::VehicleSimulator() = default;

void VehicleSimulator::Update(double delta_time) {
    if (delta_time < 0.0 || !std::isfinite(delta_time)) {
        throw std::invalid_argument("VehicleSimulator::Update - invalid delta_time");
    }
    altitude_ += (2.0 * delta_time);
    speed_ += (0.5 * delta_time);
    battery_ -= (0.1 * delta_time);
    battery_ = std::max(0.0, battery_);
    temperature_ += (0.05 * delta_time);
    timestamp_ += delta_time;
}

Telemetry VehicleSimulator::GenerateTelemetry() {
    Telemetry telemetry;
    telemetry.sequence_number = ++sequence_number_ ;
    telemetry.timestamp = timestamp_;
    telemetry.altitude = altitude_;
    telemetry.speed = speed_;
    telemetry.battery = battery_;
    telemetry.temperature = temperature_;
    return telemetry;
}
