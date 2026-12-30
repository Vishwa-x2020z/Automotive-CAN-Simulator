#pragma once
#include "CANCodec.hpp"
#include <array>
#include <string>
struct Telemetry {
    std::array<int,4> raw{};
    std::array<int,4> last{-1,-1,-1,-1};
    bool update(const CANFrame& f, int tick) {
        if (f.id < 0x100 || f.id > 0x103) return false;
        auto v = CANCodec::decode(f, static_cast<Signal>(f.id));
        if (!v) return false;
        raw[f.id-0x100] = *v;
        last[f.id-0x100] = tick;
        return true;
    }
    std::string fault(int i, int tick) const {
        if (tick-last[i] >= 3) return "U001 TIMEOUT";
        if (last[i]<0) return "WAIT";
        if (raw[i]==65535) return "S001 SENSOR";
        if (i==2 && raw[i]>=150) return "T001 OVERHEAT";
        if (i==3 && raw[i]<11500) return "B001 LOW VOLTAGE";
        return "OK";
    }
};
