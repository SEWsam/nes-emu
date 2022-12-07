#include <Mapper0.hpp>

Mapper0::Mapper0(uint8_t prgRomBanks, uint8_t chrRomBanks) : Mapper(prgRomBanks, chrRomBanks)
{}

Mapper0::~Mapper0()
{
}

// TODO: impl
uint32_t Mapper0::cpuMapRead(uint16_t addr)
{

}

uint32_t Mapper0::cpuMapWrite(uint16_t addr)
{

}

uint32_t Mapper0::ppuMapRead(uint16_t addr)
{

}

uint32_t Mapper0::ppuMapWrite(uint16_t addr)
{

}