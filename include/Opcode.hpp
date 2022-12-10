/**
 * @file Opcode.hpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief Utility types used for opcode/instruction and addressing mode lookup
 * @version 0.1
 * @date 2022-10-05
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once

#include <iostream>
#include <unordered_map>
#include <cstddef>

// single byte type alias
using Byte = unsigned char;


/**
 * @brief Addressing mode identifiers for matching
 * 
 */
enum class AddressingMode
{
    Immediate,
    ZeroPage,
    ZeroPage_X,
    ZeroPage_Y,
    Absolute,
    Absolute_X,
    Absolute_Y,
    Indirect_X,
    Indirect_Y,
    Accumulator,
    Relative,
    Implicit,
    Indirect
};

namespace Instruction {
    /**
     * @brief Instruction names for matching
     * 
     */
    enum Type
    {
        ADC, AND, ASL,
        BCC, BCS, BEQ, BIT, BMI, BNE, BPL, BRK, BVC, BVS,
        CLC, CLD, CLI, CLV, CMP, CPX, CPY, DEC, DEX, DEY,
        EOR, INC, INX, INY,
        JMP, JSR,
        LDA, LDX, LDY, LSR,
        NOP,
        ORA,
        PHA, PHP, PLA, PLP,
        ROL, ROR, RTI, RTS,
        SBC, SEC, SED, SEI, STA, STX, STY,
        TAX, TAY, TSX, TXA, TXS, TYA
    };

    static const char* Name[] =
    {
        "ADC", "AND", "ASL",
        "BCC", "BCS", "BEQ", "BIT", "BMI", "BNE", "BPL", "BRK", "BVC", "BVS",
        "CLC", "CLD", "CLI", "CLV", "CMP", "CPX", "CPY", "DEC", "DEX", "DEY",
        "EOR", "INC", "INX", "INY",
        "JMP", "JSR",
        "LDA", "LDX", "LDY", "LSR",
        "NOP",
        "ORA",
        "PHA", "PHP", "PLA", "PLP",
        "ROL", "ROR", "RTI", "RTS",
        "SBC", "SEC", "SED", "SEI", "STA", "STX", "STY",
        "TAX", "TAY", "TSX", "TXA", "TXS", "TYA" 
    };
}


/**
 * @brief Opcode type including relelvant execution time information about an instruction opcode
 * 
 */
struct Opcode
{
    Instruction::Type name;
    int len;
    int cycles;
    AddressingMode mode;
};

// Type of Opcode table map unordered_map
using OpcodeTableMap = std::unordered_map<Byte, Opcode>;

// Global Opcode Table
extern OpcodeTableMap OpcodeTable;