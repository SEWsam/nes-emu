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

namespace fs = std::filesystem;

class Cartridge
{
public:
    Cartridge();
    void loadRom(fs::path romPath);
};

