/**
 * @file Bus.hpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief Memory Bus system. "sub-busses" cbus and pbus map to the memory layout of the CPU and PPU individually.
 * @version 0.1
 * @date 2022-11-03
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once

#include "MemMap.hpp"
#include "RAM.hpp"
#include "PPUMemory.hpp"
#include "Cartridge.hpp"

class CPU;
class PPU;

/**
 * @brief Memory bus class. Connects all components using memory layout.
 * 
 */
class Bus
{
private:
    CPU* cpu;
    PPU* ppu;
    RAM* cpuRAM;
    VRAM* ppuVRAM;
    Cartridge* cartridge;

public:
    Bus(CPU& cpu, PPU& ppu, RAM& ram, VRAM& vram, Cartridge& cart);

    void attach(CPU& cpu, PPU& ppu, RAM& ram, VRAM& vram, Cartridge& cart);

    class CBus
    {
        private:
            Bus& bus;
        public:
            CBus(Bus& enclosing) : bus(enclosing) {};
            void write(uint16_t addr, uint8_t data);
            uint8_t read(uint16_t addr);
    } cbus{*this};
    class PBus
    {
        private:
            Bus& bus;
        public:
            PBus (Bus& enclosing) : bus(enclosing) {};
            void write(uint16_t addr, uint8_t data);
            uint8_t read(uint16_t addr);
    } pbus{*this};
    
};