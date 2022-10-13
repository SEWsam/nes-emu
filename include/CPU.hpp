/**
 * @file CPU.hpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief Emulated 6502 CPU class
 * @remark CPUFlags union type alias may be misidentified as an error by linting
 * @version 0.1
 * @date 2022-10-05
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once

#include "Opcode.hpp"

// std
#include <cstdint>
#include <limits>
#include <array>

/**
 * @brief Union type alias for representing CPU state flags as a single 8-bit value in memory
 * 
 */
using CPUFlags = union {
        struct 
        {
            // Carry
            uint8_t C : 1;
            // Zero
            uint8_t Z : 1;
            // Interrupt Disable
            uint8_t I : 1;
            // Decimal Mode
            uint8_t D : 1;
            // Break command
            uint8_t B : 1;
            // nop
            uint8_t _ : 1;
            // Overflow
            uint8_t V : 1;
            // Negative
            uint8_t N : 1;
        };
        uint8_t raw;
};

/**
 * @brief Main CPU class, emulating 6502 behavior
 * 
 */
class CPU
{
private:
    // Registers
    uint16_t PC;
    uint8_t SP;

    uint8_t A;
    uint8_t X;
    uint8_t Y;

    CPUFlags P;

    std::array<uint8_t, 0xFFFF> memory;

    Opcode opc;

    bool pendingNmi;
    bool pendingIrq;

    bool operandReadCrossedPage;


    uint8_t memRead(uint16_t addr);
    uint16_t memRead16(uint16_t addr);
    void memWrite(uint16_t addr, uint8_t data);
    void memWrite16(uint16_t addr, uint16_t data);

    uint8_t genericRead();
    uint16_t genericRead16();
    void genericWrite(uint8_t val);

    void sPush8(uint8_t val);
    void sPush16(uint16_t val);
    uint8_t sPop8();
    uint16_t sPop16();

    uint16_t getOperandAddr();


    void execute();
    void resolvePendingInterrupts();

    friend class CPUDebugger;

public:
    int cycles;

    void reset();
    void load(std::vector<uint8_t> prog);
    void loadRun(std::vector<uint8_t> prog);

    void run();    
    void step();



};