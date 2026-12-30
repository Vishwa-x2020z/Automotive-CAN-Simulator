# Automotive CAN Simulator

Double-click Run.cmd on Windows with Visual Studio Community 2022 Desktop C++ and CMake. Or open the solution and press Ctrl+F5. The default 60-slot console demo lasts about 12 seconds. Use --normal for healthy readings and --fast to skip pacing.

Three async ECU producers share a mutex-protected bus. The receiver waits for the producers each simulated 200 ms slot, then drains by ascending 11-bit ID, preserving equal-ID order. This models scheduling only. Electrical signaling, physical errors and CAN bit timing are outside scope.

Each run replaces can_trace.csv in the working directory. Each slot records four signal snapshots. Empty raw fields indicate missed frames. Little-endian unsigned 16-bit values represent speed in km/h (100 hex), RPM (101), Celsius plus 40 (102) and millivolts (103).

## Fault demo
Custom simulation codes and thresholds

- T001 at 110 C or above, slots 10-17
- B001 below 11.5 V, slots 20-27
- S001 reserved raw value 65535, slots 30-35
- Battery silent in slots 40-48. U001 after three consecutive missed slots, recovery at slot 49.

Expect 231 received frames in demo mode and 240 in normal mode. Both traces contain 240 rows.

## Build and test
    cmake -S . -B build
    cmake --build build --config Release
    ctest --test-dir build -C Release --output-on-failure

Tests cover priority, ties, delayed arrivals, shutdown, codec round trips, fault boundaries, recovery and both scenarios.
