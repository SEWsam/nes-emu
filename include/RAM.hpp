/**
 * @file RAM.hpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief Wrapper for std::array for use as internal CPU RAM.
 * @version 0.1
 * @date 2022-11-03
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once    

#include "MemMap.hpp"

#include <array>
#include <exception>

#include <loguru.hpp>

class RAM
{
private:
    std::array<uint8_t, 0x0800> memory;

    uint16_t mapToMemoryLayout(uint16_t addr)
    { 
        uint16_t ret;
        if (addr > CpuMemory::internalRamEnd)
        {
            throw std::runtime_error("Address out of range (RAM)");
        }
        ret = addr % CpuMemory::internalRamSize;
        LOG_F(INFO, "CPU RAM Read to (mapped) address 0x%04x", ret);
        return ret;
    };
public:
    RAM() : memory() {};
    uint8_t read(uint16_t addr) {return memory[mapToMemoryLayout(addr)];}
    void write(uint16_t addr, uint8_t data) {memory[mapToMemoryLayout(addr)] = data;}
};