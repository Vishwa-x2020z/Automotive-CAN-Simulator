#pragma once

#include "CANFrame.hpp"
#include <optional>

enum class Signal : std::uint16_t
{
    Speed = 0x100,
    RPM = 0x101,
    Temperature = 0x102,
    Battery = 0x103
};

class CANCodec
{
public:

    static CANFrame encode(
        Signal signal,
        std::uint16_t raw
    );

    static std::optional<std::uint16_t> decode(
        const CANFrame& frame,
        Signal expected
    );
};