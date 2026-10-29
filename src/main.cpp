#include <iostream>
#include "Telemetry.hpp"
#include "TelemetrySerializer.hpp"
#include "VehicleSimulator.hpp"
#include "VehicleClient.hpp"

void SimulateTelemetryGeneration(int iterations, double delta_time);
void PrintTelemetry(const Telemetry& measurement);

int main() {

    VehicleClient vehicle;
    VehicleSimulator vehicleSimulator;
    std::cout << "Attempting vehicel connection..." << std::endl;
    if (vehicle.Connect()) {
        for (int i = 0; i < 5; i++) {
            vehicleSimulator.Update(5);
            Telemetry telemetry = vehicleSimulator.GenerateTelemetry();
            if (!vehicle.SendTelemetry(telemetry)) {
                std::cout << "SENDING FAILED!!!" << '\n';
                break;
            }
        }
    }




    return 0;
}

void SimulateTelemetryGeneration(int iterations, double delta_time) {
    VehicleSimulator vehicle;
    for (int i = 0; i < iterations; ++i) {
        vehicle.Update(delta_time);
        Telemetry measurement = vehicle.GenerateTelemetry();
        PrintTelemetry(measurement);
    }
}

void PrintTelemetry(const Telemetry& measurement) {
    std::cout << "Vehicle Telemetry" << '\n';
    std::cout << "-----------------" << '\n';
    std::cout << "Sequence Number: " << measurement.sequence_number << '\n';
    std::cout << "Timestamp: " << measurement.timestamp << '\n';
    std::cout << "Altitude: " << measurement.altitude << " m"<< '\n';
    std::cout << "Speed: " << measurement.speed << " m/s" << '\n';
    std::cout << "Battery: " << measurement.battery << " %" << '\n';
    std::cout << "Temperature: " << measurement.temperature << " C" << '\n';
}