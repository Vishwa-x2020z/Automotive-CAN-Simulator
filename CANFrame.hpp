#pragma once

#include <array>
#include <cstdint>

struct CANFrame
{
    std::uint16_t id;

    std::uint8_t dlc;

    std::array<std::uint8_t, 8> data;

    bool isValid() const
    {
        return id <= 0x7FF && dlc <= data.size();
    }
};