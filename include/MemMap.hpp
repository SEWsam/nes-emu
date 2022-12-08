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

#include "base.hpp"

namespace CpuMemory
{
    // TODO: Complete Memory layout
    constexpr uint16_t internalRamBase = 0x0000;
    constexpr uint16_t internalRamSize = K(2);
    constexpr uint16_t internalRamEnd = internalRamBase + internalRamSize * 4; // mirrored * 4

    constexpr uint16_t ppuIoRegistersBase = 0x2000;
    constexpr uint16_t ppuIoRegistersSize = 8;
    constexpr uint16_t ppuIoRegistersEnd = ppuIoRegistersBase + ppuIoRegistersSize * 1024;

    constexpr uint16_t cpuIoRegistersBase = 0x4000;
    constexpr uint16_t cpuIoRegistersSize = 32;
    constexpr uint16_t cpuIoRegistersEnd = cpuIoRegistersBase + cpuIoRegistersSize;

    constexpr uint16_t expansionRomBase = 0x4020;
    constexpr uint16_t expansionRomSize = K(8) - cpuIoRegistersSize;
    constexpr uint16_t expansionRomEnd = expansionRomBase + expansionRomSize;

    constexpr uint16_t saveRamBase = 0x6000;
    constexpr uint16_t saveRamSize = K(8);
    constexpr uint16_t saveRamEnd = saveRamBase + saveRamSize;

    constexpr uint16_t progRomBase = 0x8000;
    constexpr uint16_t progRomSize = K(32);
    constexpr uint32_t progRomEnd = progRomBase + progRomSize;

    constexpr uint16_t stackBase = 0x0100;

    constexpr uint16_t nmiVector = 0xFFFA;   // + 0xFFFB
    constexpr uint16_t resetVector = 0xFFFC; // + 0xFFFD
    constexpr uint16_t irqVector = 0xFFFE;   // + 0xFFFF

}

namespace PpuMemory
{
    constexpr uint16_t ppuMemorySize = K(16);

    constexpr uint16_t vRamBase      = 0x2000;
    constexpr uint16_t vRamSize      = K(4);
    constexpr uint16_t vRamEnd       = vRamBase + K(8);  // mirrored
}