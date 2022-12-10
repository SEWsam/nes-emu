/**
 * @file Cartridge.hpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief Cartridge system wrapping program ROM.
 * @version 0.1
 * @date 2022-11-03
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once

#include "base.hpp"
#include "Mapper.hpp"

#include <filesystem>
#include <vector>
#include <memory>
#include <cstdint>

namespace fs = std::filesystem;

class Cartridge
{
private:
    std::vector<uint8_t> prgRom;
    std::vector<uint8_t> chrRom;
    std::unique_ptr<Mapper> mapper;
public:

    Cartridge(fs::path romPath);
    ~Cartridge();

    uint8_t cpuRead(uint16_t addr);
    void cpuWrite(uint16_t addr, uint8_t data);

    uint8_t ppuRead(uint16_t addr);
    void ppuWrite(uint16_t addr, uint8_t data);
};

