#include <Mapper0.hpp>

#include <MemMap.hpp>

#include <loguru.hpp>

Mapper0::Mapper0(uint8_t prgRomBanks, uint8_t chrRomBanks)
    : Mapper(prgRomBanks, chrRomBanks)
{
   LOG_F(INFO, "Created NROM Mapper (Mapper 0) [%p]", this);
}

Mapper0::~Mapper0()
{
    LOG_F(INFO, "NROM Mapper Destroyed! [%p]", this);
}

uint32_t Mapper0::cpuMapRead(uint16_t addr)
{
    if (addr >= CpuMemory::progRomBase && addr <= CpuMemory::progRomEnd) {
        return addr & (prgRomBanks > 1 ? 0x7FFF : 0x3FFF);
    }
    throw std::runtime_error("strange, looks like Mapper0 recieved an out of range address (?)");
}

uint32_t Mapper0::cpuMapWrite(uint16_t addr)
{
    if (addr >= CpuMemory::progRomBase && addr <= CpuMemory::progRomEnd) {
        return addr & (prgRomBanks > 1 ? 0x7FFF : 0x3FFF);
    }
    throw std::runtime_error("strange, looks like Mapper0 recieved an out of range address (?)");
}

uint32_t Mapper0::ppuMapRead(uint16_t addr)
{
    if (addr >= CpuMemory::progRomBase && addr <= CpuMemory::progRomEnd) {
        return addr;
    }
    throw std::runtime_error("strange, looks like Mapper0 recieved an out of range address (?)");
}

uint32_t Mapper0::ppuMapWrite(uint16_t addr)
{
    if (addr >= CpuMemory::progRomBase && addr <= CpuMemory::progRomEnd) {
        if (chrRomBanks == 0) {
            return addr;
        } else {
            throw std::runtime_error("strange, a write to CHR-ROM was attempted");
        }
    }
    throw std::runtime_error("strange, looks like Mapper0 recieved and out of range address");
}