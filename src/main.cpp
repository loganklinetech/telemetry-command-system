#include <iostream>
#include "Telemetry.hpp"
#include "TelemetrySerializer.hpp"
#include "VehicleSimulator.hpp"
#include "VehicleClient.hpp"

void SimulateTelemetryGeneration(int iterations, double delta_time);
void PrintTelemetry(const Telemetry& measurement);

int main() {
    // SimulateTelemetryGeneration(10,0.5);

    // Telemetry telemetry{};
    // telemetry.sequence_number = 90;
    // telemetry.altitude = 901;
    //
    // auto bytesArray = TelemetrySerializer::Serialize(telemetry);
    // auto restored = TelemetrySerializer::Deserialize(bytesArray);
    //
    // std::cout << "Original:" << telemetry.altitude << std::endl;
    // std::cout << "Restored:" << restored.altitude << std::endl;


    VehicleClient vehicle;
    // bool test = vehicle.Connect();
    // std::cout << "CONNECTION: " << test << std::endl;
    // if (vehicle.Connect()) {
    //     std::cout << "Connected to ground station!!!" << std::endl;
    //     std::cin.get();
    // }

    if (!vehicle.Connect()) {
        std::cout << "Failed to connect to the ground station!." << "\n";
        return 1;
    }

    std::cout << "Connected to the ground station!" << '\n';



    VehicleSimulator vehicleSimulator;
    Telemetry telemetry = vehicleSimulator.GenerateTelemetry();
    bool telemetrySend = vehicle.SendTelemetry(telemetry);
    if (telemetrySend) {
        std::cout << "Telemetry Sent!!!" << '\n';
    } else {
        std::cout << "Telemetry NOT Sent!!!" << '\n';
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