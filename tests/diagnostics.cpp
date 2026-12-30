#include "Telemetry.hpp"
int main(){
    Telemetry s;
    if(s.update({0x104,2,{}},0) || s.update({0x100,1,{}},0)) return 1;
    for(unsigned i=0;i<65536;++i)
        if(CANCodec::decode(CANCodec::encode(Signal::RPM,static_cast<std::uint16_t>(i)),Signal::RPM)!=i) return 2;
    s.update(CANCodec::encode(Signal::Temperature,150),0);
    s.update(CANCodec::encode(Signal::Battery,11499),0);
    s.update(CANCodec::encode(Signal::Speed,65535),0);
    if(s.fault(2,0)!="T001 OVERHEAT" || s.fault(3,0)!="B001 LOW VOLTAGE" ||
       s.fault(0,0)!="S001 SENSOR" || s.fault(3,3)!="U001 TIMEOUT") return 3;
    s.update(CANCodec::encode(Signal::Battery,11500),4);
    return s.fault(3,4)!="OK";
}
