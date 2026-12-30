#include "ECU.hpp"
#include <stdexcept>

// Engine ECU Constructor
EngineECU::EngineECU(
    std::uint16_t rpmValue,
    int degrees)
    : rpm(rpmValue),
    temperatureC(degrees)
{
    if (degrees < -40 || degrees > 65535 - 40)
    {
        throw std::out_of_range(
            "Temperature cannot be encoded"
        );
    }
}

// Engine ECU Transmission
std::vector<CANFrame>
EngineECU::transmit() const
{
    return
    {
        CANCodec::encode(
            Signal::RPM,
            rpm
        ),

        CANCodec::encode(
            Signal::Temperature,
            static_cast<std::uint16_t>(
                temperatureC + 40
            )
        )
    };
}

// Speed ECU Transmission
std::vector<CANFrame>
SpeedECU::transmit() const
{
    return
    {
        CANCodec::encode(
            Signal::Speed,
            kmh
        )
    };
}

// Battery ECU Transmission
std::vector<CANFrame>
BatteryECU::transmit() const
{
    return
    {
        CANCodec::encode(
            Signal::Battery,
            millivolts
        )
    };
}