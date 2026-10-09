#include <iostream>
#include "Telemetry.hpp"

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



    return 0;
}
