//
// Created by Logan Kline on 11/3/26.
//

#ifndef TELEMETRY_COMMAND_SYSTEM_ACKNOWLEDGMENTSERIALIZER_HPP
#define TELEMETRY_COMMAND_SYSTEM_ACKNOWLEDGMENTSERIALIZER_HPP
#include <array>

#include "Acknowledgment.hpp"


class AcknowledgmentSerializer {
    public:
        static std::array<uint8_t, 8> Serialize(const Acknowledgment& acknowledgment);
        static Acknowledgment Deserialize(const std::array<uint8_t, 8>& acknowledgment);
};



#endif //TELEMETRY_COMMAND_SYSTEM_ACKNOWLEDGMENTSERIALIZER_HPP
