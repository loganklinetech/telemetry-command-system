//
// Created by Logan Kline on 10/10/26.
//

#ifndef TELEMETRY_COMMAND_SYSTEM_TELEMETRYSERIALIZER_HPP
#define TELEMETRY_COMMAND_SYSTEM_TELEMETRYSERIALIZER_HPP
#include <array>

#include "Telemetry.hpp"


class TelemetrySerializer {
    public:
        static std::array<std::uint8_t, 44> Serialize(const Telemetry& telemetry);
        // static Telemetry Deserializer(const std::array<std::uint8_t, 44>& data);
};


#endif //TELEMETRY_COMMAND_SYSTEM_TELEMETRYSERIALIZER_HPP
