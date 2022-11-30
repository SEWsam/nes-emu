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

#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

class Cartridge
{
public:
    std::vector<uint8_t> vec;

    Cartridge();
    void loadRom(fs::path romPath);

    uint8_t cpuRead(uint16_t addr);
};

