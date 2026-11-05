#ifndef TELEMETRY_COMMAND_SYSTEM_ACKNOWLEDGMENT_HPP
#define TELEMETRY_COMMAND_SYSTEM_ACKNOWLEDGMENT_HPP
#include <cstdint>


enum AcknowledgmentStatus {
    SUCCESS,
    FAILURE,
};

struct Acknowledgment {
    std::uint32_t sequence_number;
    AcknowledgmentStatus status;
};

#endif //TELEMETRY_COMMAND_SYSTEM_ACKNOWLEDGMENT_HPP
