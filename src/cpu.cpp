
#include "xenon/cpu.hpp"

#include <cstdint>

namespace xenon {

Cpu::Cpu() {
    reset();
}

void Cpu::reset(uint32_t entry_point) {
    state = CpuState{};
    state.pc = entry_point;
}

bool Cpu::execute(uint32_t instruction) {
    if (state.halted) {
        return false;
    }

    const uint32_t opcode = instruction >> 26;
    const uint32_t rt = (instruction >> 21) & 0x1F;
    const uint32_t ra = (instruction >> 16) & 0x1F;
    const uint32_t rb = (instruction >> 11) & 0x1F;

    switch (opcode) {

        // ADDI: Add Immediate
        case 14: {
            const int32_t imm =
                static_cast<int16_t>(instruction & 0xFFFF);

            const uint32_t base =
                (ra == 0) ? 0 : state.gpr[ra];

            state.gpr[rt] =
                base + static_cast<uint32_t>(imm);
            break;
        }

        // ADDIS: Add Immediate Shifted
        case 15: {
            const int32_t imm =
                static_cast<int16_t>(instruction & 0xFFFF);

            const uint32_t base =
                (ra == 0) ? 0 : state.gpr[ra];

            state.gpr[rt] =
                base + (static_cast<uint32_t>(imm) << 16);
            break;
        }

        // ORI: OR Immediate
        case 24: {
            const uint32_t rs = rt;
            const uint32_t imm = instruction & 0xFFFF;

            state.gpr[ra] = state.gpr[rs] | imm;
            break;
        }

        // ORIS: OR Immediate Shifted
        case 25: {
            const uint32_t rs = rt;
            const uint32_t imm =
                (instruction & 0xFFFF) << 16;

            state.gpr[ra] = state.gpr[rs] | imm;
            break;
        }

        // Extended opcode instructions
        case 31: {
            const uint32_t xo = (instruction >> 1) & 0x3FF;

            switch (xo) {

                // ADD
                case 266:
                    state.gpr[rt] =
                        state.gpr[ra] + state.gpr[rb];
                    break;

                // OR
                case 444:
                    state.gpr[ra] =
                        state.gpr[rt] | state.gpr[rb];
                    break;

                default:
                    return false;
            }

            break;
        }

        default:
            return false;
    }

    state.pc += 4;
    return true;
}

}
