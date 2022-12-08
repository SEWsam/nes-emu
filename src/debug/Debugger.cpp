/**
 * @file Debugger.cpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief CPUDebugger implementation file
 * @version 0.1
 * @date 2022-10-05
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#include <debug/Debugger.hpp>

#include <MemMap.hpp>

// std
#include <iostream>
#include <sstream>
#include <iomanip>


/**
 * @brief Manually execute a single instruction by overwriting the current instruction at PC
 * 
 * @param opcode Opcode of instruction to execute
 * @param operand 8-bit or 16-bit operand of instruction
 */
void CPUDebugger::executeInstruction(Byte opcode, uint16_t operand)
{
    checkPtr();
    cpuPtr->memWrite(cpuPtr->PC, opcode);
    if ((operand >> 8) == 0)
    {
       cpuPtr->memWrite(cpuPtr->PC + 1, operand);
    }
    else 
    {
       cpuPtr->memWrite16(cpuPtr->PC + 1, operand);
    }

    cpuPtr->step();
}

/**
 * @brief Manually execute a single instruction by overwriting the current instruction at PC
 * 
 * @param opcode Opcode of instruction to execute
 */
void CPUDebugger::executeInstruction(Byte opcode)
{
    checkPtr();
    cpuPtr->memWrite(cpuPtr->PC, opcode);

    cpuPtr->step();
}

/**
 * @brief Reset CPU state, ready for execution without loading program ROM
 * 
 */
void CPUDebugger::debugReset()
{
    checkPtr();
    cpuPtr->memWrite16(0xFFFC, CpuMemory::progRomBase);
    cpuPtr->reset();
}

/**
 * @brief Check validity of CPU object pointer
 * 
 */
void CPUDebugger::checkPtr()
{
    if (cpuPtr == nullptr)
    {
        throw std::runtime_error("Pointer to CPU in CPUDebugger is invalid.");
    }
}

/**
 * @brief Print all CPU registers for debugging
 * 
 * @param out std::ostream to output to
 */
void CPUDebugger::printRegisters(std::ostream& out)
{
    out <<
        std::hex <<
        "A: " << (int)cpuPtr->A << '\n' <<
        "X: " << (int)cpuPtr->X << '\n' <<
        "Y: " << (int)cpuPtr->Y << '\n' <<
        '\n' << 
        "PC: " << "0x" << (int)cpuPtr->PC << '\n' <<
        "SP: " << "0x" << (int)cpuPtr->SP << '\n' <<
        '\n' <<
        "--P--" << '\n' <<
        "N: " << (cpuPtr->P.N ? "true" : "false") << '\n' <<
        "V: " << (cpuPtr->P.V ? "true" : "false") << '\n' <<
        "B: " << (cpuPtr->P.B ? "true" : "false") << '\n' <<
        "D: " << (cpuPtr->P.D ? "true" : "false") << '\n' <<
        "I: " << (cpuPtr->P.I ? "true" : "false") << '\n' <<
        "Z: " << (cpuPtr->P.Z ? "true" : "false") << '\n' <<
        "C: " << (cpuPtr->P.C ? "true" : "false") << '\n';
}

/**
 * @brief Print all CPU registers for debugging (Using default console)
 * 
 */
void CPUDebugger::printRegisters()
{
    printRegisters(defaultConsole);
}

std::string CPUDebugger::disassemble(uint16_t addr)
{
    checkPtr();
    std::stringstream ret;

    const auto initialPC = cpuPtr->PC;
    const auto initialOpcode = cpuPtr->opc;

    const Opcode instr = OpcodeTable[memRead(addr)];
    std::string name = Instruction::Name[instr.name];

    uint16_t opaddr = 0;
    // hacky stuff
    if (!(instr.mode == AddressingMode::Implicit))
    {
        cpuPtr->PC = addr;
        cpuPtr->opc = instr;
        opaddr = cpuPtr->getOperandAddr();
        cpuPtr->PC = initialPC;
        cpuPtr->opc = initialOpcode;
    }

    ret << name << " ";
    switch (instr.mode)
    {
    case AddressingMode::Absolute:
        ret << "$" << std::setfill('0') << std::setw(4) << std::hex << (int)memRead16(opaddr);
        break;
    case AddressingMode::Absolute_X:
        ret << "$" << std::setfill('0') << std::setw(4) << std::hex << (int)memRead16(opaddr) << ",X";
        break;
    case AddressingMode::Absolute_Y:
        ret << "$" << std::setfill('0') << std::setw(4) << std::hex << (int)memRead16(opaddr) << ", Y";
        break;
    case AddressingMode::ZeroPage:
    case AddressingMode::Relative:
        ret << "$" << std::setfill('0') << std::setw(2) << std::hex << (int)memRead(opaddr);
        break;
    case AddressingMode::ZeroPage_X:
        ret << "$" << std::setfill('0') << std::setw(2) << std::hex << (int)memRead(opaddr) << ",X";
        break;
    case AddressingMode::ZeroPage_Y:
        ret << "$" << std::setfill('0') << std::setw(2) << std::hex << (int)memRead(opaddr) << ",Y";
        break;
    case AddressingMode::Immediate:
        ret << "#$" << std::setfill('0') << std::setw(2) << std::hex << (int)memRead(opaddr);
        break;
    case AddressingMode::Indirect:
        ret << "($" << std::setfill('0') << std::setw(4) << std::hex << (int)memRead16(opaddr) << ")";
        break;
    case AddressingMode::Indirect_X:
        ret << "($" << std::setfill('0') << std::setw(2) << std::hex << (int)memRead(opaddr) << ",X)";
        break;
    case AddressingMode::Indirect_Y:
        ret << "($" << std::setfill('0') << std::setw(2) << std::hex << (int)memRead(opaddr) << "),Y";
        break;
    case AddressingMode::Accumulator:
        ret << "A";
        break;
    case AddressingMode::Implicit:
        ret << "";
        break;
    }

    return ret.str();
}

std::string CPUDebugger::disassemble()
{
    return disassemble(PC());
}


/**
 * @brief Write 8-bit value to debugee memory
 * 
 * @param addr address to write to
 * @param val value to write to memory
 */
void CPUDebugger::memWrite(uint16_t addr, uint8_t val)
{
    checkPtr();
    cpuPtr->memWrite(addr, val);
}

/**
 * @brief Write 16-bit vaue to debugee memory
 * 
 * @param addr address to write to
 * @param val 16-bit value to write to memory
 */
void CPUDebugger::memWrite16(uint16_t addr, uint16_t val)
{
    checkPtr();
    cpuPtr->memWrite16(addr, val);
}


/**
 * @brief Read 8-bit value from debugee memory
 * 
 * @param addr address to read from
 * @return uint8_t 8-bit value read from debugee memory
 */
uint8_t CPUDebugger::memRead(uint16_t addr)
{
    checkPtr();
    return cpuPtr->memRead(addr);
}

/**
 * @brief Read 16-bit value from debugee memory
 * 
 * @param addr address to read from
 * @return uint16_t 16-bit value read from debugee memory
 */
uint16_t CPUDebugger::memRead16(uint16_t addr)
{
    checkPtr();
    return cpuPtr->memRead16(addr);
}

/**
 * @brief Push 8-bit value onto debugee stack
 * 
 * @param val 8-bit value to push onto debugee stack
 */
void CPUDebugger::sPush8(uint8_t val)
{
    checkPtr();
    return cpuPtr->sPush8(val);
}

/**
 * @brief Push 16-bit value onto debugee stack
 * 
 * @param val 16-bit value to push onto debugee stack
 */
void CPUDebugger::sPush16(uint16_t val)
{
    checkPtr();
    return cpuPtr->sPush16(val);
}

/**
 * @brief Pop 8-bit value from debugee stack
 * 
 * @return uint8_t 8-bit value popped from debugee stack
 */
uint8_t CPUDebugger::sPop8()
{
    checkPtr();
    return cpuPtr->sPop8();
}

/**
 * @brief Pop 16-bit value from debugee stack
 * 
 * @return uint8_t 16-bit value popped from debugee stack
 */
uint16_t CPUDebugger::sPop16()
{
    checkPtr();
    return cpuPtr->sPop16();
}