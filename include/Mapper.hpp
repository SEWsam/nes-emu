#pragma once
#include <cstdint>

class Mapper {
public:
    Mapper(uint8_t prgRomBanks, uint8_t chrRomBanks)
        : prgRomBanks(prgRomBanks)
        , chrRomBanks(chrRomBanks) {};
    virtual ~Mapper() {};

    virtual uint32_t cpuMapRead(uint16_t addr) = 0;
    virtual uint32_t cpuMapWrite(uint16_t addr) = 0;

    virtual uint32_t ppuMapRead(uint16_t addr) = 0;
    virtual uint32_t ppuMapWrite(uint16_t addr) = 0;

protected:
    uint8_t prgRomBanks;
    uint8_t chrRomBanks;
};
