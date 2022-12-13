/**
 * @file NES.hpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief Root NES system
 * @version 0.1
 * @date 2022-11-04
 *
 * @copyright Copyright (c) 2022
 *
 */
#pragma once

#include "APU.hpp"
#include "Bus.hpp"
#include "CPU.hpp"
#include "Cartridge.hpp"
#include "PPU.hpp"
#include "debug/Debugger.hpp"

#include <filesystem>
#include <memory>

namespace fs = std::filesystem;

class NES {
private:
    RAM ram;
    VRAM vram;
    std::shared_ptr<Cartridge> cart;
    std::shared_ptr<Bus> bus;

    APU apu;
    CPU cpu;
    PPU ppu;

public:
    CPUDebugger debugger;

    NES();

    bool init();
    void loadCartridge(fs::path romPath);

    bool isCartridgeLoaded() { return (bool)cart; }

    void execute();
};