#include "CANBus.hpp"
#include <iostream>
#include <cstdlib>

void check(bool ok) {
    if (!ok) {
        std::cerr << "Arbitration test failed\n";
        std::exit(1);
    }
}

int main() {
    CANBus bus;
    // All four frames are ready before the first selection.
    check(bus.send({0x103, 2, {}}));
    check(bus.send({0x101, 2, {}}));
    check(bus.send({0x102, 2, {}}));
    check(bus.send({0x100, 2, {}}));
    bus.close();
    for (int id = 0x100; id <= 0x103; ++id) {
        auto f = bus.receive();
        check(f && f->id == id);
        std::cout << "0x" << std::hex << f->id << ' ';
    }
    check(!bus.receive());
    check(!bus.send({0x100, 2, {}}));

    CANBus ties;
    check(ties.send({0x101, 1, {7}}));
    check(ties.send({0x101, 1, {9}}));
    ties.close();
    for (int value : {7, 9}) {
        auto f = ties.receive();
        check(f && f->data[0] == value);
    }
    check(!ties.receive());

    CANBus late;
    check(late.send({0x103, 2, {}}));
    auto first = late.receive();
    check(late.send({0x100, 2, {}}));
    late.close();
    auto second = late.receive();
    check(first && second && first->id == 0x103 && second->id == 0x100);
    std::cout << "\nPriority, ties, late arrival and shutdown passed\n";
}
