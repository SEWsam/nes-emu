#include <Cartridge.hpp>

#include <Mapper0.hpp>
#include <ROMParsers/ines.h>

// std
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>

#include <kaitai/kaitaistream.h>
#include <loguru.hpp>

namespace fs = std::filesystem;

Cartridge::Cartridge(fs::path romPath)
    : prgRom(0)
    , chrRom(0)
{
    DLOG_F(INFO, "Creating Cartridge [%p]", this);

    LOG_F(INFO, "Loading ROM: %s", romPath.c_str());
    std::ifstream is { romPath, std::ifstream::binary };
    kaitai::kstream ks { &is };

    ines_t rom_data { &ks };
    auto prgBanks = rom_data.header()->len_prg_rom();
    auto chrBanks = rom_data.header()->len_chr_rom();
    auto mapper_num = rom_data.header()->mapper();
    auto prgRomCopy = rom_data.prg_rom();
    auto chrRomCopy = rom_data.chr_rom();

    // prgRom.reserve(prgRomCopy.size());
    // chrRom.reserve(chrRomCopy.size());

    prgRom.assign(prgRomCopy.begin(), prgRomCopy.end());
    chrRom.assign(chrRomCopy.begin(), chrRomCopy.end());

    LOG_F(INFO, "Assigning Mapper to Cartridge...");
    switch (mapper_num) {
    case 0:
        mapper = std::make_unique<Mapper0>(prgBanks, chrBanks);
        break;
    default:
        throw std::runtime_error("Unsupported Mapper Number");
    }
    LOG_F(INFO, "ROM load complete.");
}

Cartridge::~Cartridge()
{
    DLOG_F(INFO, "Cartridge destroyed! [%p]", this);
    return;
}

uint8_t Cartridge::cpuRead(uint16_t addr)
{
    return prgRom[mapper->cpuMapRead(addr)];
}

void Cartridge::cpuWrite(uint16_t addr, uint8_t data)
{
    prgRom[mapper->cpuMapWrite(addr)] = data;
}

uint8_t Cartridge::ppuRead(uint16_t addr)
{
    return prgRom[mapper->ppuMapRead(addr)];
}

void Cartridge::ppuWrite(uint16_t addr, uint8_t data)
{
    prgRom[mapper->ppuMapWrite(addr)] = data;
}