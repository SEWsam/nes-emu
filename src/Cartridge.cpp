#include <Cartridge.hpp>

#include <kaitai/kaitaistream.h>
#include <ROMParsers/ines.h>

// std
#include <iostream>
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

Cartridge::Cartridge()
{
    return;
}

void Cartridge::loadRom(fs::path romPath)
{
    std::ifstream is{romPath, std::ifstream::binary};
    kaitai::kstream ks{&is};

    ines_t rom_data{&ks};
}

uint8_t Cartridge::cpuRead(uint16_t addr)
{
    return vec[addr];
}