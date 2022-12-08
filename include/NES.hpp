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

#include "CPU.hpp"
#include "APU.hpp"
#include "PPU.hpp"
#include "debug/Debugger.hpp"

#include <memory>

class NES
{
private:
    RAM ram;
    VRAM vram;
    std::shared_ptr<Cartridge> cart;
    std::unique_ptr<Bus> bus;

    APU apu;
    CPU cpu;
    PPU ppu;


public:
    CPUDebugger debugger;

    NES();
    
    void init();
    void loadCartridge(fs::path romPath);

    void execute();
};