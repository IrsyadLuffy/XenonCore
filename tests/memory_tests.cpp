
#include "xenon/memory.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>

int main() {
    xenon::Memory memory(1024);

    // Test 1: Write and read 32-bit value
    memory.write32(0x100, 0x12345678);

    assert(memory.read32(0x100) == 0x12345678);

    // Test 2: Verify big-endian byte order
    assert(memory.read8(0x100) == 0x12);
    assert(memory.read8(0x101) == 0x34);
    assert(memory.read8(0x102) == 0x56);
    assert(memory.read8(0x103) == 0x78);

    // Test 3: 16-bit operations
    memory.write16(0x200, 0xABCD);
    assert(memory.read16(0x200) == 0xABCD);

    // Test 4: 8-bit operations
    memory.write8(0x300, 0xEF);
    assert(memory.read8(0x300) == 0xEF);

    // Test 5: Bounds checking
    bool exception_caught = false;

    try {
        memory.read32(1022);
    } catch (const std::out_of_range&) {
        exception_caught = true;
    }

    assert(exception_caught);

    std::cout << "All XenonCore memory tests passed!\n";

    return 0;
}
