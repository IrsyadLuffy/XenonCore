
#include "xenon/cpu.hpp"
#include "xenon/memory.hpp"

#include <cassert>
#include <cstdint>
#include <iostream>

static uint32_t encodeD(
    uint32_t opcode,
    uint32_t rt,
    uint32_t ra,
    uint16_t displacement
) {
    return (opcode << 26) |
           (rt << 21) |
           (ra << 16) |
           displacement;
}

int main() {
    xenon::Cpu cpu;
    xenon::Memory memory(1024);

    cpu.reset(0x1000);

    // Set base address.
    cpu.state.gpr[4] = 0x100;

    // Test 1: STW
    cpu.state.gpr[3] = 0x12345678;

    uint32_t stw = encodeD(36, 3, 4, 0x10);

    assert(cpu.execute(stw, memory));
    assert(memory.read32(0x110) == 0x12345678);

    // Test 2: LWZ
    uint32_t lwz = encodeD(32, 5, 4, 0x10);

    assert(cpu.execute(lwz, memory));
    assert(cpu.state.gpr[5] == 0x12345678);

    // Test 3: STB
    cpu.state.gpr[6] = 0xAB;

    uint32_t stb = encodeD(38, 6, 4, 0x20);

    assert(cpu.execute(stb, memory));
    assert(memory.read8(0x120) == 0xAB);

    // Test 4: LBZ
    uint32_t lbz = encodeD(34, 7, 4, 0x20);

    assert(cpu.execute(lbz, memory));
    assert(cpu.state.gpr[7] == 0xAB);

    std::cout
        << "All XenonCore CPU memory tests passed!\n";

    return 0;
}
