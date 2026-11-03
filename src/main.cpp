#include <iostream>
#include <optional>
#include <chrono>
#include <thread>
#include <stdexcept>

#include "Telemetry.hpp"
#include "VehicleSimulator.hpp"
#include "VehicleClient.hpp"
#include "Command.hpp"
#include "Acknowledgment.hpp"

void SimulateTelemetryGeneration(int iterations, double delta_time);
void PrintTelemetry(const Telemetry& measurement);

// int main() {
//     VehicleClient vehicle;
//     VehicleSimulator vehicleSimulator;
//     std::cout << "Attempting vehicle connection..." << std::endl;
//     if (vehicle.Connect()) {
//         std::optional<Command> command = vehicle.ReceiveCommand();
//
//
//
//         if (!command.has_value()) {
//             std::cerr << "Failed to receive command" << std::endl;
//             return 1;
//         }
//
//         vehicleSimulator.ProcessCommand(*command);
//
//
//         std::cout << "Received command:" << std::endl;
//         std::cout << "Sequence Number:" << command-> sequence_number << std::endl;
//
//         switch (command->type) {
//             case CommandType::START:
//                 std::cout << "Command Type: START" << std::endl;
//                 break;
//             case CommandType::STOP:
//                 std::cout << "Command Type: STOP" << std::endl;
//                 break;
//             case CommandType::RESET:
//                 std::cout << "Command Type: RESET" << std::endl;
//                 break;
//         }
//
//     if (vehicleSimulator.isRunning()) {
//         for (int i = 0; i < 5; i++) {
//             vehicleSimulator.Update(5);
//
//             Telemetry telemetry = vehicleSimulator.GenerateTelemetry();
//
//             if (!vehicle.SendTelemetry(telemetry)) {
//                 std::cerr << "Failed to send telemetry" << std::endl;
//                 return 1;
//             }
//         }
//     } else {
//             std::cout << "Vehicle is stopped. no telemtery transmitted." << std::endl;
//         }
//     } else {
//         std::cerr << "Vehicle connection failed." << std::endl;
//         return 1;
//     }
//
//
//
//     return 0;
// }
int main() {
    VehicleClient vehicle;
    VehicleSimulator vehicleSimulator;

    std::cout << "Attempting vehicle connection..." << std::endl;

    if (!vehicle.Connect()) {
        std::cerr << "Vehicle connection failed." << std::endl;
        return 1;
    }

    std::cout << "Vehicle connected." << std::endl;

    using Clock = std::chrono::steady_clock;

    const auto telemetryInterval = std::chrono::seconds(1);
    auto nextTelemetryTime = Clock::now() + telemetryInterval;

    try {
        while (true) {

            // Check for incoming commands without blocking.
            std::optional<Command> command =
                vehicle.TryReceiveCommand();

            if (command.has_value()) {
                vehicleSimulator.ProcessCommand(*command);

                std::cout << "Received command: "
                          << command->sequence_number << std::endl;

                switch (command->type) {
                    case CommandType::START:
                        std::cout << "START" << std::endl;
                        nextTelemetryTime =
                            Clock::now() + telemetryInterval;
                        break;

                    case CommandType::STOP:
                        std::cout << "STOP" << std::endl;
                        break;

                    case CommandType::RESET:
                        std::cout << "RESET" << std::endl;
                        break;
                }

                Acknowledgment acknowledgment;
                acknowledgment.sequence_number = command->sequence_number;
                acknowledgment.status = AcknowledgmentStatus::SUCCESS;

                vehicle.SendAcknowledgment(acknowledgment);
            }

            // Generate telemetry only while running.
            if (vehicleSimulator.isRunning() &&
                Clock::now() >= nextTelemetryTime) {

                vehicleSimulator.Update(1.0);

                Telemetry telemetry =
                    vehicleSimulator.GenerateTelemetry();

                if (!vehicle.SendTelemetry(telemetry)) {
                    std::cerr << "Failed to send telemetry."
                              << std::endl;
                    return 1;
                }

                nextTelemetryTime += telemetryInterval;
            }

            // Avoid consuming CPU continuously.
            std::this_thread::sleep_for(
                std::chrono::milliseconds(10)
            );
        }

    } catch (const std::exception& error) {
        std::cout << "Connection ended: "
                  << error.what() << std::endl;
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