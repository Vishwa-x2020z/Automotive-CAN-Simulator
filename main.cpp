#include "ECU.hpp"
#include "CANBus.hpp"
#include "Telemetry.hpp"
#include <future>
#include <thread>
#include <chrono>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>
#ifdef _WIN32
#include <windows.h>
#endif

bool terminal() {
#ifdef _WIN32
    DWORD mode{};
    auto h = GetStdHandle(STD_OUTPUT_HANDLE);
    return GetConsoleMode(h,&mode) && SetConsoleMode(h,mode|ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
    return false;
#endif
}

int main(int argc,char** argv) try {
    bool demo=true, fast=false;
    for(int i=1;i<argc;++i) {
        std::string arg=argv[i];
        if(arg=="--normal") demo=false;
        else if(arg=="--fast") fast=true;
        else { std::cerr<<"Options: --normal --fast\n"; return 2; }
    }
    std::ofstream csv("can_trace.csv");
    csv.exceptions(std::ios::failbit|std::ios::badbit);
    csv<<"tick,sim_ms,id,raw,status\n";
    const bool live=terminal() && !fast;
    if(live) std::cout<<"\033[2J";
    Telemetry state;
    int count=0;
    const char* labels[]={"Speed km/h","Engine RPM","Coolant C","Battery V"};
    for(int t=0;t<60;++t) {
        // Each 200 ms slot has three concurrent producers and one arbitration round.
        CANBus bus;
        int speed=40+2*(t<30?t:60-t);
        EngineECU engine(static_cast<std::uint16_t>(900+speed*28),
                         demo && t>=10 && t<18 ? 118 : 87+t/10);
        SpeedECU wheels(static_cast<std::uint16_t>(demo && t>=30 && t<36 ? 65535 : speed));
        BatteryECU battery(static_cast<std::uint16_t>(demo && t>=20 && t<28 ? 10800 : 13800));
        auto send=[&bus](const ECU* ecu) {
            for(auto f:ecu->transmit())
                if(!bus.send(f)) throw std::runtime_error("Rejected frame");
        };
        auto a=std::async(std::launch::async,send,&engine);
        auto b=std::async(std::launch::async,send,&wheels);
        auto c=std::async(std::launch::async,[&] {
            if(!(demo && t>=40 && t<49)) send(&battery);
        });
        a.get(); b.get(); c.get();
        bus.close();
        std::ostringstream panel;
        panel<<"  CAN  /  VEHICLE MONITOR     "<<(demo?"FAULT DEMO":"NORMAL")
             <<"     "<<t+1<<"/60\n  ---------------------------------------------------------\n";
        while(auto f=bus.receive()) {
            if(!state.update(*f,t)) throw std::runtime_error("Decode error");
            ++count;
        }
        for(int i=0;i<4;++i) {
            auto status=state.fault(i,t);
            bool fresh=state.last[i]==t;
            if(!fresh && status=="OK") status="MISSING";
            csv<<t<<','<<200*t<<",0x"<<std::hex<<256+i<<std::dec<<',';
            if(fresh) csv<<state.raw[i];
            csv<<','<<status<<'\n';
            panel<<"  0x"<<std::hex<<256+i<<std::dec<<"   "<<std::left<<std::setw(15)<<labels[i]
                 <<std::right<<std::setw(8);
            if(!fresh || state.raw[i]==65535) panel<<"--";
            else if(i==3) panel<<std::fixed<<std::setprecision(1)<<state.raw[i]/1000.0;
            else panel<<state.raw[i]-(i==2?40:0);
            if(!fresh && status=="OK") status="MISSING";
            panel<<"    "<<(live?(status=="OK"?"\033[36m":"\033[33m"):"")
                 <<std::left<<std::setw(19)<<status<<(live?"\033[0m":"")<<'\n';
        }
        csv.flush();
        std::cout<<(live?"\033[H":"")<<panel.str()<<"  Frames received: "<<count<<"     can_trace.csv\n"<<std::flush;
        if(!fast) std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    return count==(demo?231:240)?0:1;
} catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }

