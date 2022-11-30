/**
 * @file MemMap.hpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief Memory map constants, defining points in memory layout.
 * @version 0.1
 * @date 2022-11-03
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once

#include <cstdint>
#define K(n) (n * 1024)

namespace CpuMem {
    //TODO: Complete Memory layout
    constexpr uint16_t internalRamBase = 0x0000;
    constexpr uint16_t internalRamSize = K(2);
    constexpr uint16_t internalRamEnd = internalRamBase + internalRamSize * 4; // mirrored * 4

    constexpr uint16_t ppuIoRegistersBase = 0x2000;
    constexpr uint16_t ppuIoRegistersSize = 8;
    constexpr uint16_t ppuIoRegistersEnd = ppuIoRegistersBase + ppuIoRegistersSize * 1024;
    
    constexpr uint16_t cpuIoRegistersBase = 0x4000;


    constexpr uint16_t progRamBase    = 0x8000;
    constexpr uint16_t progRamSize    = K(32);
    constexpr uint32_t progRamEnd     = progRamBase + progRamSize;

    constexpr uint16_t stackBase      = 0x0100;

    constexpr uint16_t nmiVector      = 0xFFFA;  // + 0xFFFB
    constexpr uint16_t resetVector    = 0xFFFC; // + 0xFFFD
    constexpr uint16_t irqVector      = 0xFFFE;  // + 0xFFFF

}