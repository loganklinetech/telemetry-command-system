#include <iostream>
#include "Telemetry.hpp"
#include "VehicleSimulator.hpp"

int main() {


    Telemetry measurement;
    measurement.sequence_number = 1;
    measurement.timestamp = 1000;
    measurement.altitude = 125.4;
    measurement.speed = 14.2;
    measurement.battery = 98.5;
    measurement.temperature = 32.1;

    std::cout << "Vehicle Telemetry" << '\n';
    std::cout << "-----------------" << '\n';
    std::cout << "Sequence Number: " << measurement.sequence_number << '\n';
    std::cout << "Timestamp: " << measurement.timestamp << '\n';
    std::cout << "Altitude: " << measurement.altitude << " m"<< '\n';
    std::cout << "Speed: " << measurement.speed << " m/s" << '\n';
    std::cout << "Battery: " << measurement.battery << " %" << '\n';
    std::cout << "Temperature: " << measurement.temperature << " C" << '\n';

    VehicleSimulator vehicle;
    vehicle.Update(3.0);
    Telemetry measurement2 = vehicle.GenerateTelemetry();

    std::cout << "Vehicle Telemetry" << '\n';
    std::cout << "-----------------" << '\n';
    std::cout << "Sequence Number: " << measurement2.sequence_number << '\n';
    std::cout << "Timestamp: " << measurement2.timestamp << '\n';
    std::cout << "Altitude: " << measurement2.altitude << " m"<< '\n';
    std::cout << "Speed: " << measurement2.speed << " m/s" << '\n';
    std::cout << "Battery: " << measurement2.battery << " %" << '\n';
    std::cout << "Temperature: " << measurement2.temperature << " C" << '\n';


    return 0;
}
