#pragma once

#include "CANCodec.hpp"
#include <vector>

// Abstract Base Class
class ECU
{
public:

    virtual ~ECU() = default;

    virtual std::vector<CANFrame>
        transmit() const = 0;
};

// Engine ECU
class EngineECU final : public ECU
{
private:

    std::uint16_t rpm;
    int temperatureC;

public:

    EngineECU(
        std::uint16_t rpmValue,
        int degrees
    );

    std::vector<CANFrame>
        transmit() const override;
};

// Speed ECU
class SpeedECU final : public ECU
{
private:

    std::uint16_t kmh;

public:

    explicit SpeedECU(std::uint16_t value)
        : kmh(value)
    {
    }

    std::vector<CANFrame>
        transmit() const override;
};

// Battery ECU
class BatteryECU final : public ECU
{
private:

    std::uint16_t millivolts;

public:

    explicit BatteryECU(std::uint16_t value)
        : millivolts(value)
    {
    }

    std::vector<CANFrame>
        transmit() const override;
};