//
// Created by Logan Kline on 10/9/26.
//

#ifndef TELEMETRY_COMMAND_SYSTEM_TELEMETRY_HPP
#define TELEMETRY_COMMAND_SYSTEM_TELEMETRY_HPP
#include <cstdint>

struct Telemetry {
    std::uint32_t sequence_number{0};
    std::uint64_t timestamp{0};
    double altitude{0.0};
    double speed{0.0};
    double battery{0.0};
    double temperature{0.0};
};


#endif //TELEMETRY_COMMAND_SYSTEM_TELEMETRY_HPP
