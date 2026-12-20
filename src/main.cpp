
#include "xenon/cpu.hpp"

#include <iostream>

int main() {
    xenon::Cpu cpu;

    cpu.reset(0x1000);

    // ADDI r3, r0, 42
    const uint32_t instruction =
        (14u << 26) | (3u << 21) | 42u;

    if (!cpu.execute(instruction)) {
        std::cerr << "CPU instruction failed\n";
        return 1;
    }

    std::cout << "XenonCore CPU Prototype\n";
    std::cout << "PC: 0x" << std::hex
              << cpu.state.pc << '\n';

    std::cout << "GPR3: " << std::dec
              << cpu.state.gpr[3] << '\n';

    return cpu.state.gpr[3] == 42 ? 0 : 1;
}
