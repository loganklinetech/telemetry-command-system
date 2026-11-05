# Telemetry & Command System

A C++20 client-server application that simulates vehicle telemetry and enables bidirectional TCP communication between a vehicle and ground station.

## Features

- **TCP Networking:** Bidirectional communication using POSIX sockets.
- **Binary Protocol:** Framed messages with big-endian serialization.
- **Telemetry Simulation:** Generates altitude, speed, battery, temperature, and timestamps.
- **Command Processing:** START, STOP, and RESET commands with acknowledgments.
- **Buffered Reception:** Handles partial TCP message reception.
- **Resource Management:** RAII socket wrapper with move semantics.
- **Testing:** 42 GoogleTest unit tests and end-to-end integration testing.

## Architecture

The system consists of two executables:

- **Vehicle:** Simulates vehicle state, receives commands, and transmits telemetry.
- **Ground Station:** Sends commands, receives acknowledgments, and displays telemetry.

Communication uses an 8-byte message header followed by a binary payload.

| Message | Payload Size |
|---|---:|
| Telemetry | 44 bytes |
| Command | 8 bytes |
| Acknowledgment | 8 bytes |

## Technologies

C++20 · POSIX Sockets · CMake · GoogleTest

## Build & Run

**Requirements:** CMake 4.3+, C++20-compatible compiler, POSIX-compatible operating system.

```bash
git clone https://github.com/loganklinetech/telemetry-command-system.git
cd telemetry-command-system

cmake -S . -B build
cmake --build build
```

Start the ground station:

```bash
./build/ground_station
```

In a second terminal, start the vehicle:

```bash
./build/telemetry_command_system
```

The applications communicate over TCP on `localhost:5050`. The ground station automatically executes a START → STOP → START → RESET → START command sequence.

## Testing

Run the unit tests:

```bash
./build/vehicle_simulator_tests
```

**Verified results:**
- 42/42 unit tests passed across 7 test suites.
- All 5 end-to-end command phases completed successfully.
- Both executables exited with code 0 in the verified integration run.

## Project Status

Core functionality is complete and tested. The system uses simulated vehicle data rather than physical hardware.