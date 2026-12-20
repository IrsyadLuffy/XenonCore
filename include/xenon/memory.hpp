
#pragma once

#include <cstdint>
#include <cstddef>
#include <vector>
#include <stdexcept>

namespace xenon {

class Memory {
public:
    explicit Memory(std::size_t size)
        : data(size, 0) {}

    std::size_t size() const {
        return data.size();
    }

    // Check memory boundaries.
    void checkBounds(uint32_t address, std::size_t length) const {
        if (address > data.size() ||
            length > data.size() - address) {
            throw std::out_of_range("Xenon memory access out of bounds");
        }
    }

    // Read 8-bit value.
    uint8_t read8(uint32_t address) const {
        checkBounds(address, 1);
        return data[address];
    }

    // Read 16-bit big-endian value.
    uint16_t read16(uint32_t address) const {
        checkBounds(address, 2);

        return
            (static_cast<uint16_t>(data[address]) << 8) |
            static_cast<uint16_t>(data[address + 1]);
    }

    // Read 32-bit big-endian value.
    uint32_t read32(uint32_t address) const {
        checkBounds(address, 4);

        return
            (static_cast<uint32_t>(data[address]) << 24) |
            (static_cast<uint32_t>(data[address + 1]) << 16) |
            (static_cast<uint32_t>(data[address + 2]) << 8) |
            static_cast<uint32_t>(data[address + 3]);
    }

    // Write 8-bit value.
    void write8(uint32_t address, uint8_t value) {
        checkBounds(address, 1);
        data[address] = value;
    }

    // Write 16-bit big-endian value.
    void write16(uint32_t address, uint16_t value) {
        checkBounds(address, 2);

        data[address] = static_cast<uint8_t>(value >> 8);
        data[address + 1] = static_cast<uint8_t>(value);
    }

    // Write 32-bit big-endian value.
    void write32(uint32_t address, uint32_t value) {
        checkBounds(address, 4);

        data[address] = static_cast<uint8_t>(value >> 24);
        data[address + 1] = static_cast<uint8_t>(value >> 16);
        data[address + 2] = static_cast<uint8_t>(value >> 8);
        data[address + 3] = static_cast<uint8_t>(value);
    }

private:
    std::vector<uint8_t> data;
};

}
