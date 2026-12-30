#include "CANCodec.hpp"

// Encode a 16-bit value into a CAN frame
CANFrame CANCodec::encode(
    Signal signal,
    std::uint16_t raw)
{
    CANFrame frame{
        static_cast<std::uint16_t>(signal),
        2,
        {}
    };

    // Lower byte
    frame.data[0] =
        static_cast<std::uint8_t>(raw & 0xFF);

    // Higher byte
    frame.data[1] =
        static_cast<std::uint8_t>(raw >> 8);

    return frame;
}

// Decode a CAN frame into a 16-bit value
std::optional<std::uint16_t> CANCodec::decode(
    const CANFrame& frame,
    Signal expected)
{
    // Validate CAN frame
    if (!frame.isValid() ||
        frame.dlc != 2 ||
        frame.id != static_cast<std::uint16_t>(expected))
    {
        return std::nullopt;
    }

    // Reconstruct original value
    return static_cast<std::uint16_t>(
        frame.data[0] |
        (frame.data[1] << 8)
        );
}