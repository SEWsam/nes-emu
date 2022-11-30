#include <PPU.hpp>

#include <cstdint>

uint8_t PPU::ioRead(uint16_t addr)
{
    return addr - 1;
}