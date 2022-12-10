#include <Cartridge.hpp>

#include <kaitai/kaitaistream.h>
#include <ROMParsers/ines.h>
#include <Mapper0.hpp>

// std
#include <iostream>
#include <fstream>
#include <filesystem>
#include <exception>
#include <memory>
#include <vector>

#include <loguru.hpp>

namespace fs = std::filesystem;

Cartridge::Cartridge(fs::path romPath) : prgRom(0), chrRom(0)
{
    DLOG_F(INFO, "Constructing Cartridge @0x%x", this);

    LOG_F(INFO, "Loading ROM: %s", romPath.c_str());
    std::ifstream is{romPath, std::ifstream::binary};
    kaitai::kstream ks{&is};

    ines_t rom_data{&ks};
    auto prgBanks = rom_data.header()->len_prg_rom();
    auto chrBanks = rom_data.header()->len_chr_rom();
    auto mapper_num = rom_data.header()->mapper();
    auto prgRomCopy = rom_data.prg_rom();
    auto chrRomCopy = rom_data.chr_rom();
    

    // prgRom.reserve(prgRomCopy.size());
    // chrRom.reserve(chrRomCopy.size());

    prgRom.assign(prgRomCopy.begin(), prgRomCopy.end());
    chrRom.assign(chrRomCopy.begin(), chrRomCopy.end());

    switch(mapper_num)
    {
        case 0:
            mapper = std::make_unique<Mapper0>(prgBanks, chrBanks);
            LOG_F(INFO, "Created NROM Mapper (Mapper 0)");
            break;
        default:
            throw std::runtime_error("Unsupported Mapper Number");
    }
    LOG_F(INFO, "Loaded rom.");
}

Cartridge::~Cartridge()
{
    DLOG_F(INFO, "Cartridge @0x%x destroyed", this);
    return;
}

uint8_t Cartridge::cpuRead(uint16_t addr)
{
    DLOG_F(INFO, "CPU Read invoked on Cartrige @0x%x", this);
    return prgRom[mapper->cpuMapRead(addr)];
}

void Cartridge::cpuWrite(uint16_t addr, uint8_t data)
{
    DLOG_F(INFO, "CPU Write invoked on Cartrige @0x%x", this);
    prgRom[mapper->cpuMapWrite(addr)] = data;
}

uint8_t Cartridge::ppuRead(uint16_t addr)
{
    DLOG_F(INFO, "PPU Read invoked on Cartrige @0x%x", this);
    return prgRom[mapper->ppuMapRead(addr)];
}

void Cartridge::ppuWrite(uint16_t addr, uint8_t data)
{
    DLOG_F(INFO, "PPU Write invoked on Cartrige @0x%x", this);
    prgRom[mapper->ppuMapWrite(addr)] = data;
}