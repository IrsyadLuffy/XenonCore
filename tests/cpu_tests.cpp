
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

    // Test XOR
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 0xF0F0u;
    cpu.state.gpr[8] = 0x0FF0u;

    uint32_t xor_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (316u << 1);

    assert(cpu.execute(xor_instruction));
    assert(cpu.state.gpr[7] == 0xFF00u);

    // Test NAND
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 0xFFFF0000u;
    cpu.state.gpr[8] = 0x0F0F0F0Fu;

    uint32_t nand_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (476u << 1);

    assert(cpu.execute(nand_instruction));
    assert(cpu.state.gpr[7] == 0xF0F0FFFFu);

    // Test NOR
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 0xFFFF0000u;
    cpu.state.gpr[8] = 0x0000FFFFu;

    uint32_t nor_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (124u << 1);

    assert(cpu.execute(nor_instruction));
    assert(cpu.state.gpr[7] == 0x00000000u);

    // Test AND
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 0xFFFF0000u;
    cpu.state.gpr[8] = 0x0F0F0F0Fu;

    uint32_t and_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (28u << 1);

    assert(cpu.execute(and_instruction));
    assert(cpu.state.gpr[7] == 0x0F0F0000u);

    // Test ANDC
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 0xFFFFFFFFu;
    cpu.state.gpr[8] = 0x0F0F0F0Fu;

    uint32_t andc_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (60u << 1);

    assert(cpu.execute(andc_instruction));
    assert(cpu.state.gpr[7] == 0xF0F0F0F0u);

    // Test ORC
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 0x00000000u;
    cpu.state.gpr[8] = 0x0F0F0F0Fu;

    uint32_t orc_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (412u << 1);

    assert(cpu.execute(orc_instruction));
    assert(cpu.state.gpr[7] == 0xF0F0F0F0u);

    // Test EQV
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 0xAAAAAAAAu;
    cpu.state.gpr[8] = 0x55555555u;

    uint32_t eqv_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (284u << 1);

    assert(cpu.execute(eqv_instruction));
    assert(cpu.state.gpr[7] == 0x00000000u);

    // Test SUBF
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 0x00000010u;
    cpu.state.gpr[8] = 0x00000030u;

    uint32_t subf_instruction =
        (31u << 26) |
        (7u << 21) |
        (6u << 16) |
        (8u << 11) |
        (40u << 1);

    assert(cpu.execute(subf_instruction));
    assert(cpu.state.gpr[7] == 0x00000020u);

     // Test CNTLZW - Count Leading Zeros Word

    // Zero input should return 32.
    cpu.reset(0x1000);
    cpu.state.gpr[7] = 0x00000000u;

    uint32_t cntlzw_instruction =
        (31u << 26) |
        (7u << 21) |
        (6u << 16) |
        (26u << 1);

    assert(cpu.execute(cntlzw_instruction));
    assert(cpu.state.gpr[6] == 32u);

    // Highest bit set should return 0.
    cpu.reset(0x1000);
    cpu.state.gpr[7] = 0x80000000u;

    assert(cpu.execute(cntlzw_instruction));
    assert(cpu.state.gpr[6] == 0u);

    // Lowest bit set should return 31.
    cpu.reset(0x1000);
    cpu.state.gpr[7] = 0x00000001u;

    assert(cpu.execute(cntlzw_instruction));
    assert(cpu.state.gpr[6] == 31u);

    // 0x00F00000 should return 8.
    cpu.reset(0x1000);
    cpu.state.gpr[7] = 0x00F00000u;

    assert(cpu.execute(cntlzw_instruction));
    assert(cpu.state.gpr[6] == 8u);

    // Test RLWINM - Rotate Left Word Immediate Then AND with Mask

    // Test rotation with a full mask.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x12345678u;

    uint32_t rlwinm_instruction =
        (21u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (0u << 6) |
        (31u << 1);

    assert(cpu.execute(rlwinm_instruction));
    assert(cpu.state.gpr[7] == 0x34567812u);

    // Test masking without wraparound.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0xFFFFFFFFu;

    rlwinm_instruction =
        (21u << 26) |
        (6u << 21) |
        (7u << 16) |
        (0u << 11) |
        (8u << 6) |
        (15u << 1);

    assert(cpu.execute(rlwinm_instruction));
    assert(cpu.state.gpr[7] == 0x00FF0000u);

    // Test masking with wraparound.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0xA1234567u;

    rlwinm_instruction =
        (21u << 26) |
        (6u << 21) |
        (7u << 16) |
        (0u << 11) |
        (28u << 6) |
        (3u << 1);

    assert(cpu.execute(rlwinm_instruction));
    assert(cpu.state.gpr[7] == 0xA0000007u);

    // Test zero shift.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x87654321u;

    rlwinm_instruction =
        (21u << 26) |
        (6u << 21) |
        (7u << 16) |
        (0u << 11) |
        (0u << 6) |
        (31u << 1);

    assert(cpu.execute(rlwinm_instruction));
    assert(cpu.state.gpr[7] == 0x87654321u);

    // Test Rc - update CR0 and preserve other CR fields.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x80000000u;
    cpu.state.cr = 0x01234567u;
    cpu.state.xer = 0x80000000u;

    rlwinm_instruction =
        (21u << 26) |
        (6u << 21) |
        (7u << 16) |
        (0u << 11) |
        (0u << 6) |
        (31u << 1) |
        1u;

    assert(cpu.execute(rlwinm_instruction));
    assert(cpu.state.gpr[7] == 0x80000000u);
    assert(cpu.state.cr == 0x91234567u);
    
    // Test RLWIMI - Rotate Left Word Immediate Then Mask Insert

    // Test insertion with a full mask.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x12345678u;
    cpu.state.gpr[7] = 0xAAAAAAAAu;

    uint32_t rlwimi_instruction =
        (20u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (0u << 6) |
        (31u << 1);

    assert(cpu.execute(rlwimi_instruction));
    assert(cpu.state.gpr[7] == 0x34567812u);

    // Test insertion while preserving bits outside the mask.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0xFFFFFFFFu;
    cpu.state.gpr[7] = 0x12345678u;

    rlwimi_instruction =
        (20u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (0u << 6) |
        (15u << 1);

    assert(cpu.execute(rlwimi_instruction));
    assert(cpu.state.gpr[7] == 0xFFFF5678u);

    // Test insertion with a wrapping mask.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x12345678u;
    cpu.state.gpr[7] = 0x55555555u;

    rlwimi_instruction =
        (20u << 26) |
        (6u << 21) |
        (7u << 16) |
        (28u << 6) |
        (3u << 1);

    assert(cpu.execute(rlwimi_instruction));
    assert(cpu.state.gpr[7] == 0x15555558u);

    // Test RLWNM - Rotate Left Word Then AND with Mask

    // Test full mask with a four-bit rotation.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x12345678u;
    cpu.state.gpr[8] = 4u;

    uint32_t rlwnm_instruction =
        (23u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (0u << 6) |
        (31u << 1);

    assert(cpu.execute(rlwnm_instruction));
    assert(cpu.state.gpr[7] == 0x23456781u);

    // Test partial mask without wrapping.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x12345678u;
    cpu.state.gpr[8] = 4u;

    rlwnm_instruction =
        (23u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (8u << 6) |
        (15u << 1);

    assert(cpu.execute(rlwnm_instruction));
    assert(cpu.state.gpr[7] == 0x00450000u);

    // Test mask with wrapping.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x12345678u;
    cpu.state.gpr[8] = 4u;

    rlwnm_instruction =
        (23u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (28u << 6) |
        (3u << 1);

    assert(cpu.execute(rlwnm_instruction));
    assert(cpu.state.gpr[7] == 0x20000001u);

    // Test zero shift.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x87654321u;
    cpu.state.gpr[8] = 0u;

    rlwnm_instruction =
        (23u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (0u << 6) |
        (31u << 1);

    assert(cpu.execute(rlwnm_instruction));
    assert(cpu.state.gpr[7] == 0x87654321u);

    // Test shift amount greater than 31.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x12345678u;
    cpu.state.gpr[8] = 36u;

    rlwnm_instruction =
        (23u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (0u << 6) |
        (31u << 1);

    assert(cpu.execute(rlwnm_instruction));
    assert(cpu.state.gpr[7] == 0x23456781u);

    // Test Rc - update CR0 and preserve other CR fields.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x80000000u;
    cpu.state.gpr[8] = 4u;
    cpu.state.cr = 0x01234567u;
    cpu.state.xer = 0x80000000u;

    rlwnm_instruction =
        (23u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (0u << 6) |
        (31u << 1) |
        1u;

    assert(cpu.execute(rlwnm_instruction));
    assert(cpu.state.gpr[7] == 0x00000008u);
    assert(cpu.state.cr == 0x51234567u);

// Test SLW - Shift Left Word

// Test normal shift.
cpu.reset(0x1000);
cpu.state.gpr[6] = 0x12345678u;
cpu.state.gpr[8] = 4u;

uint32_t slw_instruction =
    (31u << 26) |
    (6u << 21) |
    (7u << 16) |
    (8u << 11) |
    (24u << 1);

assert(cpu.execute(slw_instruction));
assert(cpu.state.gpr[7] == 0x23456780u);

// Test zero shift.
cpu.reset(0x1000);
cpu.state.gpr[6] = 0x87654321u;
cpu.state.gpr[8] = 0u;

slw_instruction =
    (31u << 26) |
    (6u << 21) |
    (7u << 16) |
    (8u << 11) |
    (24u << 1);

assert(cpu.execute(slw_instruction));
assert(cpu.state.gpr[7] == 0x87654321u);

// Test shift amount of 32.
cpu.reset(0x1000);
cpu.state.gpr[6] = 0x12345678u;
cpu.state.gpr[8] = 32u;

slw_instruction =
    (31u << 26) |
    (6u << 21) |
    (7u << 16) |
    (8u << 11) |
    (24u << 1);

assert(cpu.execute(slw_instruction));
assert(cpu.state.gpr[7] == 0u);

// Test shift amount of 63.
cpu.reset(0x1000);
cpu.state.gpr[6] = 0xFFFFFFFFu;
cpu.state.gpr[8] = 63u;

slw_instruction =
    (31u << 26) |
    (6u << 21) |
    (7u << 16) |
    (8u << 11) |
    (24u << 1);

assert(cpu.execute(slw_instruction));
assert(cpu.state.gpr[7] == 0u);
    
// Test Rc - update CR0 and preserve other CR fields.
cpu.reset(0x1000);
cpu.state.gpr[6] = 0x40000000u;
cpu.state.gpr[8] = 1u;
cpu.state.cr = 0x01234567u;
cpu.state.xer = 0x80000000u;

slw_instruction =
    (31u << 26) |
    (6u << 21) |
    (7u << 16) |
    (8u << 11) |
    (24u << 1) |
    1u;

assert(cpu.execute(slw_instruction));
assert(cpu.state.gpr[7] == 0x80000000u);
assert(cpu.state.cr == 0x91234567u);

// Verify SLW uses only the low six shift-count bits and preserves XER.
cpu.reset(0x1000);
cpu.state.gpr[6] = 0x00000003u;
cpu.state.gpr[8] = 0xFFFFFFC1u;
cpu.state.xer = 0xE0000000u;

slw_instruction =
    (31u << 26) |
    (6u << 21) |
    (7u << 16) |
    (8u << 11) |
    (24u << 1);

assert(cpu.execute(slw_instruction));
assert(cpu.state.gpr[7] == 0x00000006u);
assert(cpu.state.xer == 0xE0000000u);
        
    // Test SRW - Shift Right Word

    // Test normal shift.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x12345678u;
    cpu.state.gpr[8] = 4u;

    uint32_t srw_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (536u << 1);

    assert(cpu.execute(srw_instruction));
    assert(cpu.state.gpr[7] == 0x01234567u);

    // Test zero shift.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x87654321u;
    cpu.state.gpr[8] = 0u;

    srw_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (536u << 1);

    assert(cpu.execute(srw_instruction));
    assert(cpu.state.gpr[7] == 0x87654321u);

    // Verify SRW uses only the low six shift-count bits and preserves XER.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x80000003u;
    cpu.state.gpr[8] = 0xFFFFFFC1u;
    cpu.state.xer = 0xE0000000u;

    srw_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (536u << 1);

    assert(cpu.execute(srw_instruction));
    assert(cpu.state.gpr[7] == 0x40000001u);
    assert(cpu.state.xer == 0xE0000000u);

    // Test shift amount of 32.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x12345678u;
    cpu.state.gpr[8] = 32u;

    srw_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (536u << 1);

    assert(cpu.execute(srw_instruction));
    assert(cpu.state.gpr[7] == 0u);

    // Test shift amount of 63.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0xFFFFFFFFu;
    cpu.state.gpr[8] = 63u;

    srw_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (536u << 1);

    assert(cpu.execute(srw_instruction));
    assert(cpu.state.gpr[7] == 0u);

    // Test Rc - update CR0 and preserve other CR fields.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x80000000u;
    cpu.state.gpr[8] = 1u;
    cpu.state.cr = 0x01234567u;
    cpu.state.xer = 0x80000000u;

    srw_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (536u << 1) |
        1u;

    assert(cpu.execute(srw_instruction));
    assert(cpu.state.gpr[7] == 0x40000000u);
    assert(cpu.state.cr == 0x51234567u);

// Test shift amount of 31.
cpu.reset(0x1000);
cpu.state.gpr[6] = 0xFFFFFFFFu;
cpu.state.gpr[8] = 31u;

srw_instruction =
    (31u << 26) |
    (6u << 21) |
    (7u << 16) |
    (8u << 11) |
    (536u << 1);

assert(cpu.execute(srw_instruction));
assert(cpu.state.gpr[7] == 1u);

// Test Rc disabled - preserve condition register.
cpu.reset(0x1000);
cpu.state.gpr[6] = 0x80000000u;
cpu.state.gpr[8] = 1u;
cpu.state.cr = 0x12345678u;

srw_instruction =
    (31u << 26) |
    (6u << 21) |
    (7u << 16) |
    (8u << 11) |
    (536u << 1);

assert(cpu.execute(srw_instruction));
assert(cpu.state.gpr[7] == 0x40000000u);
assert(cpu.state.cr == 0x12345678u);
        
    // Test SRAW - Shift Right Algebraic Word

    // Test positive source.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x00000040u;
    cpu.state.gpr[8] = 2u;

    uint32_t sraw_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (792u << 1);

    assert(cpu.execute(sraw_instruction));
    assert(cpu.state.gpr[7] == 0x00000010u);

    // Test negative source.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0xFFFFFFF0u;
    cpu.state.gpr[8] = 2u;

    assert(cpu.execute(sraw_instruction));
    assert(cpu.state.gpr[7] == 0xFFFFFFFCu);

    // Test shift amount of 31.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x80000000u;
    cpu.state.gpr[8] = 31u;

    assert(cpu.execute(sraw_instruction));
    assert(cpu.state.gpr[7] == 0xFFFFFFFFu);

    // Test shift amount of 32.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x80000000u;
    cpu.state.gpr[8] = 32u;

    assert(cpu.execute(sraw_instruction));
    assert(cpu.state.gpr[7] == 0xFFFFFFFFu);

    // Test shift amount of 32 with positive source.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x40000000u;
    cpu.state.gpr[8] = 32u;

    assert(cpu.execute(sraw_instruction));
    assert(cpu.state.gpr[7] == 0u);

     // Test shift amount of 63.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x80000000u;
    cpu.state.gpr[8] = 63u;

    assert(cpu.execute(sraw_instruction));
    assert(cpu.state.gpr[7] == 0xFFFFFFFFu);

    // Test XER CA when shifting out nonzero bits.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x80000003u;
    cpu.state.gpr[8] = 1u;
    cpu.state.xer = 0u;

    assert(cpu.execute(sraw_instruction));
    assert(cpu.state.gpr[7] == 0xC0000001u);
    assert(cpu.state.xer & 0x20000000u);    

    // Test XER CA remains clear when shifted-out bits are zero.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x80000000u;
    cpu.state.gpr[8] = 1u;
    cpu.state.xer = 0u;

    assert(cpu.execute(sraw_instruction));
    assert(cpu.state.gpr[7] == 0xC0000000u);
    assert((cpu.state.xer & 0x20000000u) == 0u);

    // Test SRAW preserves XER bits other than CA.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x80000003u;
    cpu.state.gpr[8] = 1u;
    cpu.state.xer = 0xC0000000u;

    assert(cpu.execute(sraw_instruction));
    assert(cpu.state.gpr[7] == 0xC0000001u);
    assert(cpu.state.xer == 0xE0000000u);
    
    // Test SRAW with Rc set updates CR0 and preserves CR1-CR7.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x80000000u;
    cpu.state.gpr[8] = 1u;
    cpu.state.xer = 0x80000000u;
    cpu.state.cr = 0x01234567u;

    uint32_t sraw_record_instruction = sraw_instruction | 1u;

    assert(cpu.execute(sraw_record_instruction));
    assert(cpu.state.gpr[7] == 0xC0000000u);
    assert((cpu.state.cr >> 28) == 0x9u);
    assert((cpu.state.cr & 0x0FFFFFFFu) == 0x01234567u);

    // Test SRAW shift zero clears CA and leaves the source unchanged.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x87654321u;
    cpu.state.gpr[8] = 0u;
    cpu.state.xer = 0x20000000u;

    assert(cpu.execute(sraw_instruction));
    assert(cpu.state.gpr[7] == 0x87654321u);
    assert((cpu.state.xer & 0x20000000u) == 0u);

    // Test SRAW shift 32 sets CA for a negative source.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x80000000u;
    cpu.state.gpr[8] = 32u;

    assert(cpu.execute(sraw_instruction));
    assert(cpu.state.gpr[7] == 0xFFFFFFFFu);
    assert((cpu.state.xer & 0x20000000u) != 0u);

    // Test SRAW shift 32 clears CA for a positive source.
    cpu.reset(0x1000);
    cpu.state.gpr[6] = 0x7FFFFFFFu;
    cpu.state.gpr[8] = 32u;
    cpu.state.xer = 0x20000000u;

    assert(cpu.execute(sraw_instruction));
    assert(cpu.state.gpr[7] == 0u);
    assert((cpu.state.xer & 0x20000000u) == 0u);

    // Test ADD
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 0x00000010u;
    cpu.state.gpr[8] = 0x00000030u;

    uint32_t add_instruction =
        (31u << 26) |
        (7u << 21) |
        (6u << 16) |
        (8u << 11) |
        (266u << 1);

    assert(cpu.execute(add_instruction));
    assert(cpu.state.gpr[7] == 0x00000040u);

    // Test OR
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 0xF0000000u;
    cpu.state.gpr[8] = 0x0000000Fu;

    uint32_t or_instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (444u << 1);

    assert(cpu.execute(or_instruction));
    assert(cpu.state.gpr[7] == 0xF000000Fu);

    // Test unconditional branch (B)
    cpu.reset(0x1000);

    uint32_t branch_instruction =
        (18u << 26) |
        8u;

    assert(cpu.execute(branch_instruction));
    assert(cpu.state.pc == 0x1008);

    // Test unconditional branch with link (BL)
    cpu.reset(0x1000);

    uint32_t branch_link_instruction =
        (18u << 26) |
        8u |
        1u;

    assert(cpu.execute(branch_link_instruction));
    assert(cpu.state.pc == 0x1008);
    assert(cpu.state.lr == 0x1004);

    // Test conditional branch (BC) - condition true
    cpu.reset(0x1000);

    cpu.state.cr = (1u << 29);

    uint32_t bc_instruction =
        (16u << 26) |
        (12u << 21) |
        (2u << 16) |
        8u;

    assert(cpu.execute(bc_instruction));
    assert(cpu.state.pc == 0x1008);

    // Test conditional branch (BC) - condition false
    cpu.reset(0x1000);

    cpu.state.cr = 0;

    assert(cpu.execute(bc_instruction));
    assert(cpu.state.pc == 0x1004);

    // Test conditional branch (BC) - CTR not zero
    cpu.reset(0x1000);

    cpu.state.ctr = 2;

    uint32_t bc_ctr_instruction =
        (16u << 26) |
        (16u << 21) |
        8u;

    assert(cpu.execute(bc_ctr_instruction));
    assert(cpu.state.ctr == 1);
    assert(cpu.state.pc == 0x1008);

    // Test conditional branch (BC) - CTR reaches zero
    cpu.reset(0x1000);

    cpu.state.ctr = 1;

    assert(cpu.execute(bc_ctr_instruction));
    assert(cpu.state.ctr == 0);
    assert(cpu.state.pc == 0x1004);

    // Test conditional branch (BC) - CTR and CR both pass
    cpu.reset(0x1000);

    cpu.state.ctr = 2;
    cpu.state.cr = (1u << 29);

    uint32_t bc_ctr_cr_instruction =
        (16u << 26) |
        (8u << 21) |
        (2u << 16) |
        8u;

    assert(cpu.execute(bc_ctr_cr_instruction));
    assert(cpu.state.ctr == 1);
    assert(cpu.state.pc == 0x1008);

    // Test conditional branch (BC) - CTR passes but CR fails
    cpu.reset(0x1000);

    cpu.state.ctr = 2;
    cpu.state.cr = 0;

    assert(cpu.execute(bc_ctr_cr_instruction));
    assert(cpu.state.ctr == 1);
    assert(cpu.state.pc == 0x1004);

    // Test conditional branch (BC) - ignore CTR, CR true
    cpu.reset(0x1000);

    cpu.state.ctr = 0;
    cpu.state.cr = (1u << 29);

    uint32_t bc_ignore_ctr_instruction =
        (16u << 26) |
        (12u << 21) |
        (2u << 16) |
        8u;

    assert(cpu.execute(bc_ignore_ctr_instruction));
    assert(cpu.state.ctr == 0);
    assert(cpu.state.pc == 0x1008);

    // Test conditional branch (BC) - ignore CR, CTR not zero
    cpu.reset(0x1000);

    cpu.state.ctr = 2;
    cpu.state.cr = 0;

    uint32_t bc_ignore_cr_instruction =
        (16u << 26) |
        (16u << 21) |
        8u;

    assert(cpu.execute(bc_ignore_cr_instruction));
    assert(cpu.state.ctr == 1);
    assert(cpu.state.pc == 0x1008);

    // Test conditional branch (BC) - ignore both CTR and CR
    cpu.reset(0x1000);

    cpu.state.ctr = 0;
    cpu.state.cr = 0;

    uint32_t bc_ignore_both_instruction =
        (16u << 26) |
        (20u << 21) |
        8u;

    assert(cpu.execute(bc_ignore_both_instruction));
    assert(cpu.state.ctr == 0);
    assert(cpu.state.pc == 0x1008);

    // Test CMPW - less than
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 10;
    cpu.state.gpr[8] = 20;

    uint32_t cmpw_instruction =
        (31u << 26) |
        (6u << 16) |
        (8u << 11);

    assert(cpu.execute(cmpw_instruction));
    assert((cpu.state.cr >> 28) == 0x8);

    // Test CMPW - greater than
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 30;
    cpu.state.gpr[8] = 20;

    assert(cpu.execute(cmpw_instruction));
    assert((cpu.state.cr >> 28) == 0x4);

    // Test CMPW - equal
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 20;
    cpu.state.gpr[8] = 20;

    assert(cpu.execute(cmpw_instruction));
    assert((cpu.state.cr >> 28) == 0x2);


    // Test CMPW - negative signed comparison
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 0xFFFFFFF6u; // -10
    cpu.state.gpr[8] = 5u;

    uint32_t cmpw_negative_instruction =
        (31u << 26) |
        (6u << 16) |
        (8u << 11);

    assert(cpu.execute(cmpw_negative_instruction));
    assert((cpu.state.cr >> 28) == 0x8);

    // Test CMPW - comparison into CR2
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 30u;
    cpu.state.gpr[8] = 20u;

    uint32_t cmpw_cr2_instruction =
        (31u << 26) |
        (2u << 23) |
        (6u << 16) |
        (8u << 11);

    assert(cpu.execute(cmpw_cr2_instruction));
    assert(((cpu.state.cr >> 20) & 0xF) == 0x4);

    // Test CMPW - XER Summary Overflow propagation
    cpu.reset(0x1000);

    cpu.state.gpr[6] = 10u;
    cpu.state.gpr[8] = 20u;
    cpu.state.xer = 0x80000000u;

    assert(cpu.execute(cmpw_negative_instruction));
    assert((cpu.state.cr >> 28) == 0x9);

    // Test CMPW - reject L bit (64-bit comparison form)
    cpu.reset(0x1000);
    cpu.state.cr = 0x12345678;

    uint32_t cmpw_invalid_l =
        cmpw_negative_instruction | (1u << 21);

    assert(!cpu.execute(cmpw_invalid_l));
    assert(cpu.state.cr == 0x12345678);

    // Test CMPW - reject reserved bit 22
    cpu.reset(0x1000);
    cpu.state.cr = 0x12345678;

    uint32_t cmpw_invalid_reserved =
        cmpw_negative_instruction | (1u << 22);

    assert(!cpu.execute(cmpw_invalid_reserved));
    assert(cpu.state.cr == 0x12345678);

    // Test CMPW - reject Rc bit
    cpu.reset(0x1000);
    cpu.state.cr = 0x12345678;

    uint32_t cmpw_invalid_rc =
        cmpw_negative_instruction | 1u;

    assert(!cpu.execute(cmpw_invalid_rc));
    assert(cpu.state.cr == 0x12345678);
    
    // Test CRAND - both source bits set
    cpu.reset(0x1000);

    cpu.state.cr =
        (1u << (31 - 5)) |
        (1u << (31 - 7));

    uint32_t crand_instruction =
        (19u << 26) |
        (3u << 21) |
        (5u << 16) |
        (7u << 11) |
        (257u << 1);

    assert(cpu.execute(crand_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) != 0);

    // Test CRAND - one source bit clear
    cpu.reset(0x1000);

    cpu.state.cr = (1u << (31 - 5));

    assert(cpu.execute(crand_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) == 0);

    // Test CROR - both source bits set
    cpu.reset(0x1000);

    cpu.state.cr =
        (1u << (31 - 5)) |
        (1u << (31 - 7));

    uint32_t cror_instruction =
        (19u << 26) |
        (3u << 21) |
        (5u << 16) |
        (7u << 11) |
        (449u << 1);

    assert(cpu.execute(cror_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) != 0);

    // Test CROR - both source bits clear
    cpu.reset(0x1000);
    cpu.state.cr = 0;

    assert(cpu.execute(cror_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) == 0);

    // Test CRXOR - both source bits set
    cpu.reset(0x1000);

    cpu.state.cr =
        (1u << (31 - 5)) |
        (1u << (31 - 7));

    uint32_t crxor_instruction =
        (19u << 26) |
        (3u << 21) |
        (5u << 16) |
        (7u << 11) |
        (193u << 1);

    assert(cpu.execute(crxor_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) == 0);

    // Test CRXOR - only source A set
    cpu.reset(0x1000);
    cpu.state.cr = (1u << (31 - 5));

    assert(cpu.execute(crxor_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) != 0);

    // Test CRXOR - both source bits clear
    cpu.reset(0x1000);
    cpu.state.cr = 0;

    assert(cpu.execute(crxor_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) == 0);

    // Test CRNOR - both source bits clear
    cpu.reset(0x1000);
    cpu.state.cr = 0;

    uint32_t crnor_instruction =
        (19u << 26) |
        (3u << 21) |
        (5u << 16) |
        (7u << 11) |
        (33u << 1);

    assert(cpu.execute(crnor_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) != 0);

    // Test CRNOR - source A set
    cpu.reset(0x1000);
    cpu.state.cr = (1u << (31 - 5));

    assert(cpu.execute(crnor_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) == 0);

    // Test CRNOR - source B set
    cpu.reset(0x1000);
    cpu.state.cr = (1u << (31 - 7));

    assert(cpu.execute(crnor_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) == 0);

    // Test CRANDC - both source bits set
    cpu.reset(0x1000);
    cpu.state.cr =
        (1u << (31 - 5)) |
        (1u << (31 - 7));

    uint32_t crandc_instruction =
        (19u << 26) |
        (3u << 21) |
        (5u << 16) |
        (7u << 11) |
        (129u << 1);

    assert(cpu.execute(crandc_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) == 0);

    // Test CRANDC - source A set, source B clear
    cpu.reset(0x1000);
    cpu.state.cr = (1u << (31 - 5));

    assert(cpu.execute(crandc_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) != 0);

    // Test CRANDC - both source bits clear
    cpu.reset(0x1000);
    cpu.state.cr = 0;

    assert(cpu.execute(crandc_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) == 0);

    // Test CRORC - both source bits clear
    cpu.reset(0x1000);
    cpu.state.cr = 0;

    uint32_t crorc_instruction =
        (19u << 26) |
        (3u << 21) |
        (5u << 16) |
        (7u << 11) |
        (417u << 1);

    assert(cpu.execute(crorc_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) != 0);

    // Test CRORC - source A clear, source B set
    cpu.reset(0x1000);
    cpu.state.cr = (1u << (31 - 7));

    assert(cpu.execute(crorc_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) == 0);

    // Test CRNAND - both source bits clear
    cpu.reset(0x1000);
    cpu.state.cr = 0;

    uint32_t crnand_instruction =
        (19u << 26) |
        (3u << 21) |
        (5u << 16) |
        (7u << 11) |
        (225u << 1);

    assert(cpu.execute(crnand_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) != 0);

    // Test CRNAND - both source bits set
    cpu.reset(0x1000);
    cpu.state.cr =
        (1u << (31 - 5)) |
        (1u << (31 - 7));

    assert(cpu.execute(crnand_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) == 0);

    // Test CREQV - both source bits clear
    cpu.reset(0x1000);
    cpu.state.cr = 0;

    uint32_t creqv_instruction =
        (19u << 26) |
        (3u << 21) |
        (5u << 16) |
        (7u << 11) |
        (289u << 1);

    assert(cpu.execute(creqv_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) != 0);

    // Test CREQV - both source bits set
    cpu.reset(0x1000);
    cpu.state.cr =
        (1u << (31 - 5)) |
        (1u << (31 - 7));

    assert(cpu.execute(creqv_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) != 0);

    // Test CREQV - source bits differ
    cpu.reset(0x1000);
    cpu.state.cr = (1u << (31 - 5));

    assert(cpu.execute(creqv_instruction));
    assert((cpu.state.cr & (1u << (31 - 3))) == 0);

    // Test MCRF - copy CR2 into CR5
    cpu.reset(0x1000);
    cpu.state.cr = 0x12345678;

    uint32_t mcrf_instruction =
        (19u << 26) |
        (5u << 23) |
        (2u << 18);

    assert(cpu.execute(mcrf_instruction));

    // CR2 (3) should be copied into CR5
    assert(cpu.state.cr == 0x12345378);

    // Test MCRXR - transfer XER status bits into CR2
    cpu.reset(0x1000);
    cpu.state.cr = 0x12345678;
    cpu.state.xer = 0xA0000005;

    uint32_t mcrxr_instruction =
        (31u << 26) |
        (2u << 23) |
        (512u << 1);

    assert(cpu.execute(mcrxr_instruction));

    // SO -> LT, OV -> GT, CA -> EQ
    assert(cpu.state.cr == 0x12A45678);

    // XER status bits must be cleared
    assert(cpu.state.xer == 0x00000005);

    // Test MCRXR - reject reserved bit 11
    cpu.reset(0x1000);
    cpu.state.cr = 0x12345678;
    cpu.state.xer = 0xE0000000u;

    uint32_t mcrxr_invalid =
        (31u << 26) |
        (2u << 23) |
        (512u << 1) |
        (1u << 11);

    assert(!cpu.execute(mcrxr_invalid));
    assert(cpu.state.cr == 0x12345678);
    assert(cpu.state.xer == 0xE0000000u);

    // Test MCRXR - reject Rc bit
    cpu.reset(0x1000);
    cpu.state.cr = 0x87654321;
    cpu.state.xer = 0xE0000000u;

    mcrxr_invalid =
        (31u << 26) |
        (2u << 23) |
        (512u << 1) |
        1u;

    assert(!cpu.execute(mcrxr_invalid));
    assert(cpu.state.cr == 0x87654321);
    assert(cpu.state.xer == 0xE0000000u);

    // Test MTCRF - update CR0 only
    cpu.reset(0x1000);
    cpu.state.cr = 0x12345678;
    cpu.state.gpr[3] = 0xA2345678;

    uint32_t mtcrf_instruction =
        (31u << 26) |
        (3u << 21) |
        (0x80u << 12) |
        (144u << 1);

    assert(cpu.execute(mtcrf_instruction));
    assert(cpu.state.cr == 0xA2345678);

    // Test MTCRF - update CR2 and CR5
    cpu.reset(0x1000);
    cpu.state.cr = 0xAAAAAAAA;
    cpu.state.gpr[3] = 0x12345678;

    mtcrf_instruction =
        (31u << 26) |
        (3u << 21) |
        (0x24u << 12) |
        (144u << 1);

    assert(cpu.execute(mtcrf_instruction));
    assert(cpu.state.cr == 0xAA3AA6AA);

    // Test MTCRF - reject reserved bit 20
    cpu.reset(0x1000);
    cpu.state.cr = 0x12345678;
    cpu.state.gpr[3] = 0xFFFFFFFF;

    mtcrf_instruction =
        (31u << 26) |
        (3u << 21) |
        (0x80u << 12) |
        (1u << 20) |
        (144u << 1);

    assert(!cpu.execute(mtcrf_instruction));
    assert(cpu.state.cr == 0x12345678);

    // Test MTCRF - reject reserved bit 11
    cpu.reset(0x1000);

    mtcrf_instruction =
        (31u << 26) |
        (3u << 21) |
        (0x80u << 12) |
        (1u << 11) |
        (144u << 1);

    assert(!cpu.execute(mtcrf_instruction));

    // Test MTCRF - reject Rc bit
    cpu.reset(0x1000);

    mtcrf_instruction =
        (31u << 26) |
        (3u << 21) |
        (0x80u << 12) |
        (144u << 1) |
        1u;

    assert(!cpu.execute(mtcrf_instruction));

    // Test MFCR - copy entire CR into GPR3
    cpu.reset(0x1000);
    cpu.state.cr = 0x12345678;
    cpu.state.gpr[3] = 0;

    uint32_t mfcr_instruction =
        (31u << 26) |
        (3u << 21) |
        (19u << 1);

    assert(cpu.execute(mfcr_instruction));

    // GPR3 should receive the entire CR value
    assert(cpu.state.gpr[3] == 0x12345678);

    // CR must remain unchanged
    assert(cpu.state.cr == 0x12345678);
    
    std::cout << "All XenonCore CPU tests passed!\n";

    return 0;
}
