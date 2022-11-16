#pragma once

#include <array>
#include <cstdio>

template <size_t size>
class NESMemory
{
private:
    std::array<uint8_t, size> memory;

    virtual uint16_t mapToMemoryLayout(uint16_t addr) = 0;

public:
    uint8_t read(uint16_t addr) {return memory[mapToMemoryLayout(addr)];}
    void write(uint16_t addr, uint8_t data) {memory[mapToMemoryLayout(addr)] = data;}
};