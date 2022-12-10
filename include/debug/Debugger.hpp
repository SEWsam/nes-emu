/**
 * @file Debugger.hpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief CPUDebugger class file, friend of CPU class with special access for debugging purposes.
 * @attention attention Default console is set to std::cout unless the CPUDEBUGGER_USE_NULL_DEFAULT_CONSOLE macro is defined.
 *  In that case, the nullstream global object is used (no output)
 * @version 0.1
 * @date 2022-10-05
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once

#include "../CPU.hpp"

#ifndef CPUDEBUGGER_USE_NULL_DEFAULT_CONSOLE
#include <iostream>
#define DEFAULT_CONSOLE std::cout
#else
#include "../base.hpp"
#define DEFAULT_CONSOLE  nullstream
#endif

/**
 * @brief Friend of CPU class, provides access to private members for debugging purposes
 * 
 */
class CPUDebugger
{
private:
    CPU* cpuPtr;
    std::ostream& defaultConsole;

    void checkPtr();
public:
    CPUDebugger() : defaultConsole(DEFAULT_CONSOLE) {};

    /**
     * @brief Construct a new CPUDebugger object (Using default console)
     * 
     * @param cpu CPU object to debug
     */
    CPUDebugger(CPU& cpu) : cpuPtr(&cpu), defaultConsole(DEFAULT_CONSOLE) {}
    /**
     * @brief Construct a new CPUDebugger object using a specified std::ostream object as a console.
     * 
     * @param cpu CPU object to debug
     * @param c std::ostream to use for console output
     */
    CPUDebugger(CPU& cpu, std::ostream& c) : cpuPtr(&cpu), defaultConsole(c) {}
    ~CPUDebugger() {detach(); }

    /**
     * @brief Attach new CPU object to this CPUDebugger object (update CPU pointer)
     * 
     * @param cpu CPU object to debug
     */
    void attach(CPU& cpu) {cpuPtr = &cpu; }

    /**
     * @brief Detach current CPU object being debugged (set CPU pointer null)
     * 
     */
    void detach() {cpuPtr = nullptr; }

    void printRegisters(std::ostream& out);
    void printRegisters();

    std::string disassemble();
    std::string disassemble(uint16_t addr);

    void executeInstruction(Byte opcode, uint16_t operand);
    void executeInstruction(Byte opcode);

    void debugReset();

    std::ostream& print() & {return defaultConsole;};


    const uint8_t& A() const& {return cpuPtr->A;};
    uint8_t& A() & {return cpuPtr->A;};
    uint8_t&& A() && {return std::move(cpuPtr->A);};

    const uint8_t& X() const& {return cpuPtr->X;};
    uint8_t& X() & {return cpuPtr->X;};
    uint8_t&& X() && {return std::move(cpuPtr->X);};
    
    const uint8_t& Y() const& {return cpuPtr->Y;};
    uint8_t& Y() & {return cpuPtr->Y;};
    uint8_t&& Y() && {return std::move(cpuPtr->Y);};

    const CPUFlags& P() const& {return cpuPtr->P;};
    CPUFlags& P() & {return cpuPtr->P;};
    CPUFlags&& P() && {return std::move(cpuPtr->P);};

    const uint16_t& PC() const& {return cpuPtr->PC;};
    uint16_t& PC() & {return cpuPtr->PC;};
    uint16_t&& PC() && {return std::move(cpuPtr->PC);};

    const uint8_t& SP() const& {return cpuPtr->SP;};
    uint8_t& SP() & {return cpuPtr->SP;};
    uint8_t&& SP() && {return std::move(cpuPtr->SP);};

    void memWrite(uint16_t addr, uint8_t val);
    void memWrite16(uint16_t addr, uint16_t val);

    uint8_t memRead(uint16_t addr);
    uint16_t memRead16(uint16_t addr);

    void sPush8(uint8_t val);
    void sPush16(uint16_t val);
    uint8_t sPop8();
    uint16_t sPop16();

    uint16_t nexPC();

    // TODO: once busses are implemented, allow both bus-based "safe" memory writing, and forced "unsafe" writes.
};