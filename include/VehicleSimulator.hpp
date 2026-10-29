//
// Created by Logan Kline on 10/9/26.
//

#ifndef TELEMETRY_COMMAND_SYSTEM_VEHICLESIMULATOR_HPP
#define TELEMETRY_COMMAND_SYSTEM_VEHICLESIMULATOR_HPP
#include "Command.hpp"
#include "Telemetry.hpp"

enum class VehicleState {
    STOPPED,
    RUNNING
};

class VehicleSimulator {
    public:
        VehicleSimulator();
        void Update(double delta_time);
        Telemetry GenerateTelemetry();
        void ProcessCommand(const Command& command);
        bool isRunning() const;
        void Reset();
    private:
        VehicleState state_ = VehicleState::STOPPED;

        std::uint32_t sequence_number_{0};
        double timestamp_{0};
        double altitude_{0.0};
        double speed_{0.0};
        double battery_{100.0};
        double temperature_{0.0};


};




#endif //TELEMETRY_COMMAND_SYSTEM_VEHICLESIMULATOR_HPP
