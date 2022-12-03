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

class NES
{
private:
    RAM ram;
    VRAM vram;
    Cartridge cart;
    Bus bus;

    APU apu;
    CPU cpu;
    PPU ppu;

    CPUDebugger debugger;

public:
    NES();

    bool stop = false;
    void execute();
};