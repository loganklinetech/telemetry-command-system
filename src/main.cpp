#include <iostream>
#include "Telemetry.hpp"
#include "TelemetrySerializer.hpp"
#include "VehicleSimulator.hpp"
#include "VehicleClient.hpp"
#include <optional>
#include "Command.hpp"

void SimulateTelemetryGeneration(int iterations, double delta_time);
void PrintTelemetry(const Telemetry& measurement);

int main() {

    VehicleClient vehicle;
    VehicleSimulator vehicleSimulator;
    std::cout << "Attempting vehicel connection..." << std::endl;
    if (vehicle.Connect()) {

        std::optional<Command> command = vehicle.ReceiveCommand();

        if (!command.has_value()) {
            std::cerr << "Failed to receive command" << std::endl;
            return 1;
        }

        std::cout << "Received command:" << std::endl;
        std::cout << "Sequence Number:" << command-> sequence_number << std::endl;

        switch (command->type) {
            case CommandType::START:
                std::cout << "Command Type: START" << std::endl;
                break;
            case CommandType::STOP:
                std::cout << "Command Type: STOP" << std::endl;
                break;
            case CommandType::RESET:
                std::cout << "Command Type: RESET" << std::endl;
                break;
        }

        for (int i = 0; i < 5; i++) {

            vehicleSimulator.Update(5);
            Telemetry telemetry = vehicleSimulator.GenerateTelemetry();
            if (!vehicle.SendTelemetry(telemetry)) {
                std::cout << "SENDING FAILED!!!" << '\n';
                return 1;
            }
        }
    } else {
        std::cerr << "Vehilcle connedction failed" << std::endl;
        return 1;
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