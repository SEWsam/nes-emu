#include <cstdint>

namespace CpuMem {
    //TODO: Complete Memory layout
    constexpr uint16_t progRamBase    = 0x8000;

    constexpr uint16_t stackbase      = 0x0100;

    constexpr uint16_t nmiVector      = 0xFFFA;  // + 0xFFFB
    constexpr uint16_t resetVector    = 0xFFFC; // + 0xFFFD
    constexpr uint16_t irqVector      = 0xFFFE;  // + 0xFFFF

}