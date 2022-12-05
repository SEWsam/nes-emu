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

#include <filesystem>
#include <array>

namespace fs = std::filesystem;

class Cartridge
{
private:
    std::array<uint8_t, K(4) * 128> prg_rom;
public:

    Cartridge();
    void loadRom(fs::path romPath);

    uint8_t read(uint16_t addr);
    void write(uint16_t addr, uint8_t data);
};

