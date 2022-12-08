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

namespace fs = std::filesystem;

Cartridge::Cartridge(fs::path romPath)
{
    std::ifstream is{romPath, std::ifstream::binary};
    kaitai::kstream ks{&is};

    ines_t rom_data{&ks};
    auto prgBanks = rom_data.header()->len_prg_rom();
    auto chrBanks = rom_data.header()->len_chr_rom();
    auto mapper_num = rom_data.header()->mapper();

    prgRom.assign(std::begin(rom_data.prg_rom()), std::end(rom_data.prg_rom()));
    chrRom.assign(std::begin(rom_data.chr_rom()), std::end(rom_data.chr_rom()));

    switch(mapper_num)
    {
        case 0:
            mapper = std::make_unique<Mapper0>(prgBanks, chrBanks);
            break;
        default:
            throw std::runtime_error("Unsupported Mapper Number");
    }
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