#pragma once
#include "Mapper.hpp"

#include <cstdint>

class Mapper0 final : public Mapper {
public:
    Mapper0(uint8_t prgRomBanks, uint8_t chrRomBanks);
    virtual ~Mapper0();

    uint32_t cpuMapRead(uint16_t addr) override;
    uint32_t cpuMapWrite(uint16_t addr) override;

    uint32_t ppuMapRead(uint16_t addr) override;
    uint32_t ppuMapWrite(uint16_t addr) override;
};