
#pragma once

#include <array>
#include <cstdint>

namespace xenon {
class Memory;
struct CpuState {
    std::array<uint32_t, 32> gpr{};

    uint32_t pc = 0;
    uint32_t lr = 0;
    uint32_t ctr = 0;
    uint32_t cr = 0;
    uint32_t xer = 0;

    bool halted = false;
};

class Cpu {
public:
    Cpu();

    void reset(uint32_t entry_point = 0);

    // Execute one PowerPC instruction.
    bool execute(uint32_t instruction);
    // Execute one PowerPC instruction with memory access.
    bool execute(uint32_t instruction, Memory& memory);

    CpuState state;
};

}
