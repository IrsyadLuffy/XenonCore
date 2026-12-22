
#include "xenon/cpu.hpp"
#include "xenon/memory.hpp"

#include <cstdint>

namespace xenon {

Cpu::Cpu() {
    reset();
}

void Cpu::reset(uint32_t entry_point) {
    state = CpuState{};
    state.pc = entry_point;
}

// Execute arithmetic and logical instructions.
bool Cpu::execute(uint32_t instruction) {
    if (state.halted) {
        return false;
    }

    const uint32_t opcode = instruction >> 26;
    const uint32_t rt = (instruction >> 21) & 0x1F;
    const uint32_t ra = (instruction >> 16) & 0x1F;
    const uint32_t rb = (instruction >> 11) & 0x1F;

    switch (opcode) {
    
    // Unconditional Branch (b)
    case 18: {
        int32_t displacement =
            static_cast<int32_t>(instruction & 0x03FFFFFC);

        if (displacement & 0x02000000) {
            displacement -= 0x04000000;
        }

        const bool absolute = (instruction & 2) != 0;
        const bool link = (instruction & 1) != 0;

        if (link) {
            state.lr = state.pc + 4;
        }

        const uint32_t target = absolute
            ? static_cast<uint32_t>(displacement)
            : state.pc + static_cast<uint32_t>(displacement);

        state.pc = target - 4;
        break;
    }
        
        // Conditional Branch (bc)
        case 16: {
    const uint32_t bo = (instruction >> 21) & 0x1F;
    const uint32_t bi = (instruction >> 16) & 0x1F;

    const int32_t displacement =
        static_cast<int16_t>(instruction & 0xFFFC);

    bool ctr_ok = true;
    bool cond_ok = true;

    // Check and decrement CTR.
    if ((bo & 0x04) == 0) {
        state.ctr--;
        ctr_ok = ((state.ctr != 0) != ((bo & 0x02) != 0));
    }

    // Check the condition register.
    if ((bo & 0x10) == 0) {
        const bool cr_bit =
            ((state.cr >> (31 - bi)) & 1) != 0;

        cond_ok = (cr_bit == ((bo & 0x08) != 0));
    }

    // Update link register if LK is set.
    if (instruction & 1) {
        state.lr = state.pc + 4;
    }

    // Execute branch if both conditions pass.
    if (ctr_ok && cond_ok) {
        const bool absolute = (instruction & 2) != 0;

        const uint32_t target = absolute
            ? static_cast<uint32_t>(displacement)
            : state.pc + static_cast<uint32_t>(displacement);

        state.pc = target - 4;
    }

    break;
}

        // ADDI
        case 14: {
            const int32_t imm =
                static_cast<int16_t>(instruction & 0xFFFF);

            const uint32_t base =
                (ra == 0) ? 0 : state.gpr[ra];

            state.gpr[rt] =
                base + static_cast<uint32_t>(imm);
            break;
        }

        // ADDIS
        case 15: {
            const int32_t imm =
                static_cast<int16_t>(instruction & 0xFFFF);

            const uint32_t base =
                (ra == 0) ? 0 : state.gpr[ra];

            state.gpr[rt] =
                base + (static_cast<uint32_t>(imm) << 16);
            break;
        }

        // ORI
        case 24: {
            state.gpr[ra] =
                state.gpr[rt] | (instruction & 0xFFFF);
            break;
        }

        // ORIS
        case 25: {
            state.gpr[ra] =
                state.gpr[rt] |
                ((instruction & 0xFFFF) << 16);
            break;
        }
// RLWIMI - Rotate Left Word Immediate Then Mask Insert
case 20: {
    const uint32_t sh =
        (instruction >> 11) & 0x1F;

    const uint32_t mb =
        (instruction >> 6) & 0x1F;

    const uint32_t me =
        (instruction >> 1) & 0x1F;

    const uint32_t source = state.gpr[rt];

    // Rotate the source register left.
    const uint32_t rotated =
        (source << sh) |
        (source >> ((32 - sh) & 0x1F));

    // Construct the PowerPC MSB-first mask.
    uint32_t mask = 0;
    uint32_t bit = mb;

    while (true) {
        mask |= 1u << (31 - bit);

        if (bit == me) {
            break;
        }

        bit = (bit + 1) & 0x1F;
    }

    // Insert selected rotated bits into the destination.
    const uint32_t result =
        (state.gpr[ra] & ~mask) |
        (rotated & mask);

    state.gpr[ra] = result;

    // Update CR0 when Rc is set.
    if (instruction & 1u) {
        uint32_t cr0 = 0;

        if (result & 0x80000000u) {
            cr0 |= 0x8;
        } else if (result == 0) {
            cr0 |= 0x2;
        } else {
            cr0 |= 0x4;
        }

        if (state.xer & 0x80000000u) {
            cr0 |= 0x1;
        }

        state.cr =
            (state.cr & 0x0FFFFFFFu) |
            (cr0 << 28);
    }

    break;
}
        // RLWNM - Rotate Left Word Then AND with Mask
        case 23: {
            const uint32_t sh =
                state.gpr[rb] & 0x1F;

            const uint32_t mb =
                (instruction >> 6) & 0x1F;

            const uint32_t me =
                (instruction >> 1) & 0x1F;

            const uint32_t source = state.gpr[rt];

            // Rotate the source register left.
            const uint32_t rotated =
                (source << sh) |
                (source >> ((32 - sh) & 0x1F));

            // Construct the PowerPC MSB-first mask.
            uint32_t mask = 0;
            uint32_t bit = mb;

            while (true) {
                mask |= 1u << (31 - bit);

                if (bit == me) {
                    break;
                }

                bit = (bit + 1) & 0x1F;
            }

            // Apply the mask to the rotated source.
            const uint32_t result = rotated & mask;

            state.gpr[ra] = result;

            // Update CR0 when Rc is set.
            if (instruction & 1u) {
                uint32_t cr0 = 0;

                if (result & 0x80000000u) {
                    cr0 |= 0x8;
                } else if (result == 0) {
                    cr0 |= 0x2;
                } else {
                    cr0 |= 0x4;
                }

                if (state.xer & 0x80000000u) {
                    cr0 |= 0x1;
                }

                state.cr =
                    (state.cr & 0x0FFFFFFFu) |
                    (cr0 << 28);
            }

            break;
        }
        // RLWINM - Rotate Left Word Immediate Then AND with Mask
        case 21: {
            const uint32_t sh =
                (instruction >> 11) & 0x1F;

            const uint32_t mb =
                (instruction >> 6) & 0x1F;

            const uint32_t me =
                (instruction >> 1) & 0x1F;

            const uint32_t source = state.gpr[rt];

            // Rotate the source register left.
            const uint32_t rotated =
                (source << sh) |
                (source >> ((32 - sh) & 0x1F));

            // Construct the PowerPC MSB-first mask.
            uint32_t mask = 0;

            uint32_t bit = mb;

            while (true) {
                mask |= 1u << (31 - bit);

                if (bit == me) {
                    break;
                }

                bit = (bit + 1) & 0x1F;
            }

            const uint32_t result = rotated & mask;

            state.gpr[ra] = result;

            // Update CR0 when Rc is set.
            if (instruction & 1) {
                uint32_t cr0 = 0;

                if (result & 0x80000000u) {
                    cr0 |= 0x8;
                } else if (result == 0) {
                    cr0 |= 0x2;
                } else {
                    cr0 |= 0x4;
                }

                if (state.xer & 0x80000000u) {
                    cr0 |= 0x1;
                }

                state.cr =
                    (state.cr & 0x0FFFFFFFu) |
                    (cr0 << 28);
            }

            break;
        }
        
        // CR logical instructions
        case 19: {
            const uint32_t xo =
                (instruction >> 1) & 0x3FF;

            const uint32_t bt =
                (instruction >> 21) & 0x1F;

            const uint32_t ba =
                (instruction >> 16) & 0x1F;

            const uint32_t bb =
                (instruction >> 11) & 0x1F;

            switch (xo) {

                // MCRF
                case 0: {
                    const uint32_t bf =
                        (instruction >> 23) & 0x7;

                    const uint32_t bfa =
                        (instruction >> 18) & 0x7;

                    const uint32_t destination_shift =
                        (7 - bf) * 4;

                    const uint32_t source_shift =
                        (7 - bfa) * 4;

                    const uint32_t source_field =
                        (state.cr >> source_shift) & 0xF;

                    state.cr =
                        (state.cr & ~(0xFu << destination_shift)) |
                        (source_field << destination_shift);

                    break;
                }
                
                // CRAND
                case 257: {
                    const uint32_t bit_bt = 1u << (31 - bt);
                    const uint32_t bit_ba = 1u << (31 - ba);
                    const uint32_t bit_bb = 1u << (31 - bb);

                    const bool result =
                        (state.cr & bit_ba) &&
                        (state.cr & bit_bb);

                    state.cr =
                        (state.cr & ~bit_bt) |
                        (result ? bit_bt : 0);

                    break;
                }
                // CROR
                case 449: {
                    const uint32_t bit_bt = 1u << (31 - bt);
                    const uint32_t bit_ba = 1u << (31 - ba);
                    const uint32_t bit_bb = 1u << (31 - bb);

                    const bool result =
                        (state.cr & bit_ba) ||
                        (state.cr & bit_bb);

                    state.cr =
                        (state.cr & ~bit_bt) |
                        (result ? bit_bt : 0);

                    break;
                }
                 
                // CRXOR
                case 193: {
                    const uint32_t bit_bt = 1u << (31 - bt);
                    const uint32_t bit_ba = 1u << (31 - ba);
                    const uint32_t bit_bb = 1u << (31 - bb);

                    const bool result =
                        static_cast<bool>(state.cr & bit_ba) ^
                        static_cast<bool>(state.cr & bit_bb);

                    state.cr =
                        (state.cr & ~bit_bt) |
                        (result ? bit_bt : 0);

                    break;
                }

                // CRNOR
                case 33: {
                    const uint32_t bit_bt = 1u << (31 - bt);
                    const uint32_t bit_ba = 1u << (31 - ba);
                    const uint32_t bit_bb = 1u << (31 - bb);

                    const bool result =
                        !(static_cast<bool>(state.cr & bit_ba) ||
                          static_cast<bool>(state.cr & bit_bb));

                    state.cr =
                        (state.cr & ~bit_bt) |
                        (result ? bit_bt : 0);

                    break;
                }

                // CRANDC
                case 129: {
                    const uint32_t bit_bt = 1u << (31 - bt);
                    const uint32_t bit_ba = 1u << (31 - ba);
                    const uint32_t bit_bb = 1u << (31 - bb);

                    const bool result =
                        (state.cr & bit_ba) &&
                        !(state.cr & bit_bb);

                    state.cr =
                        (state.cr & ~bit_bt) |
                        (result ? bit_bt : 0);

                    break;
                }
                
                // CRORC
                case 417: {
                    const uint32_t bit_bt = 1u << (31 - bt);
                    const uint32_t bit_ba = 1u << (31 - ba);
                    const uint32_t bit_bb = 1u << (31 - bb);

                    const bool result =
                        (state.cr & bit_ba) ||
                        !(state.cr & bit_bb);

                    state.cr =
                        (state.cr & ~bit_bt) |
                        (result ? bit_bt : 0);

                    break;
                }

                // CRNAND
                case 225: {
                    const uint32_t bit_bt = 1u << (31 - bt);
                    const uint32_t bit_ba = 1u << (31 - ba);
                    const uint32_t bit_bb = 1u << (31 - bb);

                    const bool result =
                        !((state.cr & bit_ba) &&
                          (state.cr & bit_bb));

                    state.cr =
                        (state.cr & ~bit_bt) |
                        (result ? bit_bt : 0);

                    break;
                }

                // CREQV
                case 289: {
                    const uint32_t bit_bt = 1u << (31 - bt);
                    const uint32_t bit_ba = 1u << (31 - ba);
                    const uint32_t bit_bb = 1u << (31 - bb);

                    const bool result =
                        !(static_cast<bool>(state.cr & bit_ba) ^
                          static_cast<bool>(state.cr & bit_bb));

                    state.cr =
                        (state.cr & ~bit_bt) |
                        (result ? bit_bt : 0);

                    break;
                }

                default:
                    return false;
            }

            break;
        }


        // Extended opcode instructions
        case 31: {
            const uint32_t xo =
                (instruction >> 1) & 0x3FF;

            switch (xo) {

            // CMPW - Compare Word
            case 0: {
                const uint32_t l =
                    (instruction >> 21) & 0x1;

                const uint32_t reserved =
                    ((instruction >> 22) & 0x1) |
                    (instruction & 0x1);

                if (l != 0 || reserved != 0) {
                    return false;
                }
                const uint32_t bf = (instruction >> 23) & 0x07;

                const int32_t lhs =
                    static_cast<int32_t>(state.gpr[ra]);

                const int32_t rhs =
                    static_cast<int32_t>(state.gpr[rb]);

                uint32_t cr_field = 0;

                if (lhs < rhs) {
                    cr_field = 0x8;
                } else if (lhs > rhs) {
                    cr_field = 0x4;
                } else {
                    cr_field = 0x2;
                }

                if (state.xer & 0x80000000u) {
                    cr_field |= 0x1;
                }

                const uint32_t shift = 28 - (bf * 4);
                const uint32_t mask = 0xFu << shift;

                state.cr =
                    (state.cr & ~mask) |
                    (cr_field << shift);

                break;
            }

                // MCRXR - Move XER to Condition Register
                case 512: {
                        
                    const uint32_t reserved =
                        ((instruction >> 11) & 0xFFF) |
                        (instruction & 0x1);

                    if (reserved != 0) {
                        return false;
                    }
                    const uint32_t bf =
                        (instruction >> 23) & 0x07;

                    const uint32_t shift =
                        28 - (bf * 4);

                    // Transfer XER SO, OV and CA into CR.
                    const uint32_t xer_field =
                        (state.xer >> 28) & 0x0E;

                    const uint32_t mask =
                        0xFu << shift;

                    state.cr =
                        (state.cr & ~mask) |
                        (xer_field << shift);

                    // Clear XER SO, OV and CA.
                    state.xer &= ~0xE0000000u;

                    break;
             }
                // MFCR - Move From Condition Register
                case 19: {
                    const uint32_t reserved =
                        ((instruction >> 11) & 0x3FF) |
                        (instruction & 0x1);

                    if (reserved != 0) {
                        return false;
             }

                   const uint32_t rt =
                       (instruction >> 21) & 0x1F;

                       state.gpr[rt] = state.cr;

               break;
             }
                
                // MTCRF - Move To Condition Register Fields
                case 144: {
                    const uint32_t rs =
                        (instruction >> 21) & 0x1F;

                    const uint32_t fxm =
                        (instruction >> 12) & 0xFF;

                    const uint32_t reserved =
                        ((instruction >> 20) & 0x1) |
                        ((instruction >> 11) & 0x1) |
                        (instruction & 0x1);

                    if (reserved != 0) {
                        return false;
                    }

                    const uint32_t source =
                        state.gpr[rs];

                    for (uint32_t field = 0; field < 8; ++field) {
                        const uint32_t field_bit =
                            1u << (7 - field);

                        if (fxm & field_bit) {
                            const uint32_t shift =
                                28 - (field * 4);

                            const uint32_t mask =
                                0xFu << shift;

                            const uint32_t value =
                                (source >> shift) & 0xF;

                            state.cr =
                                (state.cr & ~mask) |
                                (value << shift);
                        }
                    }

                    break;
                }

                // CNTLZW - Count Leading Zeros Word
                case 26: {
                    const uint32_t source = state.gpr[rt];

                    state.gpr[ra] = (source == 0)
                        ? 32
                        : static_cast<uint32_t>(__builtin_clz(source));

                    break;
                 }

                // SLW - Shift Left Word
case 24: {
        if (instruction & (1u << 10)) {
        return false;
    }
    const uint32_t shift = state.gpr[rb] & 0x3F;
    const uint32_t source = state.gpr[rt];

    uint32_t result = 0;

    if (shift < 32) {
        result = source << shift;
    }

    state.gpr[ra] = result;

    // Update CR0 when Rc is set.
    if (instruction & 1u) {
        uint32_t cr0 = 0;

        if (result & 0x80000000u) {
            cr0 |= 0x8;
        } else if (result == 0) {
            cr0 |= 0x2;
        } else {
            cr0 |= 0x4;
        }

        if (state.xer & 0x80000000u) {
            cr0 |= 0x1;
        }

        state.cr =
            (state.cr & 0x0FFFFFFFu) |
            (cr0 << 28);
    }

        break;
}

// SRW - Shift Right Word
case 536: {

    const uint32_t shift = state.gpr[rb] & 0x3F;
    const uint32_t source = state.gpr[rt];

    const uint32_t result =
        (shift < 32) ? (source >> shift) : 0;

    state.gpr[ra] = result;

    // Update CR0 when Rc is set.
    if (instruction & 1u) {
        uint32_t cr0 = 0;

        if (result & 0x80000000u) {
            cr0 |= 0x8;
        } else if (result == 0) {
            cr0 |= 0x2;
        } else {
            cr0 |= 0x4;
        }

        if (state.xer & 0x80000000u) {
            cr0 |= 0x1;
        }

        state.cr =
            (state.cr & 0x0FFFFFFFu) |
            (cr0 << 28);
    }

    break;
}
         // SRAW - Shift Right Algebraic Word
        case 792: {
            const uint32_t shift = state.gpr[rb] & 0x3F;
            const uint32_t source = state.gpr[rt];
            const int32_t signed_source =
                static_cast<int32_t>(source);

                        uint32_t result = source;

            if (shift >= 32) {
                result = (signed_source < 0)
                    ? 0xFFFFFFFFu
                    : 0u;
            } else if (shift != 0) {
                result = source >> shift;

                if (signed_source < 0) {
                    result |= (~0u << (32 - shift));
                }
            }

            state.gpr[ra] = result;

            // Update CR0 when Rc is set.
            if (instruction & 1u) {
                uint32_t cr0 = 0;

                if (result & 0x80000000u) {
                    cr0 |= 0x8;
                } else if (result == 0) {
                    cr0 |= 0x2;
                } else {
                    cr0 |= 0x4;
                }

                if (state.xer & 0x80000000u) {
                    cr0 |= 0x1;
                }

                state.cr =
                    (state.cr & 0x0FFFFFFFu) |
                    (cr0 << 28);
            }

            // Update XER CA when bits shifted out are nonzero
            // and the original source is negative.
            bool carry = false;

            if (signed_source < 0 && shift != 0) {
                if (shift >= 32) {
                    carry = true;
                } else {
                    const uint32_t mask = (1u << shift) - 1u;
                    carry = (source & mask) != 0;
                }
            }

            if (carry) {
                state.xer |= 0x20000000u;
            } else {
                state.xer &= ~0x20000000u;
            }

            break;
        }               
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

                // ORC
                case 412:
                    state.gpr[ra] = state.gpr[rt] | ~state.gpr[rb];
                    break;

                // SUBF
                case 40:
                    state.gpr[rt] = state.gpr[rb] - state.gpr[ra];
                    break;
                
                // XOR
                case 316:
                    state.gpr[ra] = state.gpr[rt] ^ state.gpr[rb];
                    break;

                // EQV
                case 284:
                    state.gpr[ra] = ~(state.gpr[rt] ^ state.gpr[rb]);
                    break;

                // AND
                case 28:
                    state.gpr[ra] = state.gpr[rt] & state.gpr[rb];
                    break;

                // ANDC
                case 60:
                    state.gpr[ra] = state.gpr[rt] & ~state.gpr[rb];
                    break;

                // NAND
                case 476:
                    state.gpr[ra] = ~(state.gpr[rt] & state.gpr[rb]);
                    break;

                // NOR
                case 124:
                    state.gpr[ra] = ~(state.gpr[rt] | state.gpr[rb]);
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

// Execute memory instructions.
bool Cpu::execute(uint32_t instruction, Memory& memory) {
    if (state.halted) {
        return false;
    }

    const uint32_t opcode = instruction >> 26;
    const uint32_t rt = (instruction >> 21) & 0x1F;
    const uint32_t ra = (instruction >> 16) & 0x1F;

    const int32_t displacement =
        static_cast<int16_t>(instruction & 0xFFFF);

    const uint32_t base =
        (ra == 0) ? 0 : state.gpr[ra];

    const uint32_t address =
        base + static_cast<uint32_t>(displacement);

    switch (opcode) {

        // LWZ: Load Word and Zero
        case 32:
            state.gpr[rt] = memory.read32(address);
            break;

        // LBZ: Load Byte and Zero
        case 34:
            state.gpr[rt] = memory.read8(address);
            break;

        // STW: Store Word
        case 36:
            memory.write32(address, state.gpr[rt]);
            break;

        // STB: Store Byte
        case 38:
            memory.write8(
                address,
                static_cast<uint8_t>(state.gpr[rt])
            );
            break;

        default:
            return execute(instruction);
    }

    state.pc += 4;
    return true;
}

}
