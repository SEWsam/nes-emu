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
#include "Memory.hpp"

#include <array>
#include <exception>

class RAM : public NESMemory<0x0800>
{
private:
    uint16_t mapToMemoryLayout(uint16_t addr)
    {
        if (addr > CpuMem::internalRamEnd)
        {
            throw std::runtime_error("Address out of range (RAM)");
        }
        return addr % CpuMem::internalRamSize;
    };
};