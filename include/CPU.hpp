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
#include "RAM.hpp"
#include "Bus.hpp"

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
            bool C : 1;
            // Zero
            bool Z : 1;
            // Interrupt Disable
            bool I : 1;
            // Decimal Mode
            bool D : 1;
            // Break command
            bool B : 1;
            // nop
            bool _ : 1;
            // Overflow
            bool V : 1;
            // Negative
            bool N : 1;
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

    Bus::CBus* bus;

    Opcode opc;

    bool pendingNmi = false;
    bool pendingIrq = false;

    bool operandReadCrossedPage = false;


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

    void attachBus(Bus::CBus& cbus) {bus = &cbus;}

    void reset();
    void load(std::vector<uint8_t> prog);
    void loadRun(std::vector<uint8_t> prog);

    void irq();
    void nmi();

    uint8_t cpuRead(uint16_t addr);
    void cpuWrite(uint16_t addr, uint8_t data);

    void run();    
    void step();



};