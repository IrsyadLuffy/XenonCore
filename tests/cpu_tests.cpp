
#include "xenon/cpu.hpp"

#include <cassert>
#include <iostream>

int main() {
    xenon::Cpu cpu;

    // Test ADDI
    cpu.reset(0x1000);

    uint32_t addi =
        (14u << 26) | (3u << 21) | 42u;

    assert(cpu.execute(addi));
    assert(cpu.state.gpr[3] == 42);
    assert(cpu.state.pc == 0x1004);

    // Test ADDI with negative immediate
    uint32_t negative_addi =
        (14u << 26) |
        (4u << 21) |
        (3u << 16) |
        0xFFFEu;

    assert(cpu.execute(negative_addi));
    assert(cpu.state.gpr[4] == 40);

    // Test ORI
    uint32_t ori =
        (24u << 26) |
        (4u << 21) |
        (5u << 16) |
        0x00F0u;

    assert(cpu.execute(ori));
    assert(cpu.state.gpr[5] == (40u | 0x00F0u));

    std::cout << "All XenonCore CPU tests passed!\n";

    return 0;
}
