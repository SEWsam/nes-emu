/**
 * @file instruction_helper.hpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief Helpers for testing CPU instructions
 * @version 0.1
 * @date 2022-10-05
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once


#include <optional>
#include <vector>

/**
 * @brief Generate a vector containing program code for testing purposes
 * @details Automatically generates a vector with program code, properly packing values into little-endian format
 * 
 * @param opcode Opcode to be tested
 * @param operand Operand of opcode/instruction
 * @return std::vector<uint8_t> vecotr containing program code
 */
inline std::vector<uint8_t> program(unsigned char opcode, std::optional<uint16_t> operand = std::nullopt) 
{
    std::vector<uint8_t> prog;
    prog.push_back(opcode);
    if (operand)
    {
        auto op = *operand;
        if ((op >> 8) != 0) 
        {
            uint8_t leastSigByte = (op & 0xff);
            uint8_t mostSigByte = (op >> 8);
            prog.push_back(leastSigByte);
            prog.push_back(mostSigByte);
        }
        else
        {
            prog.push_back((op & 0xff));
        }
    }

    return prog;
}

/**
 * @brief Macro for quickly generating branching instruction tests
 * 
 */
#define BRANCH_TEST(opcode, flag_name, val) \
    auto rel = GENERATE(range(1, 255)); \
    auto flag_name = GENERATE(0, 1); \
    auto prog = program(opcode, rel); \
    cpu.load(prog); \
    cpu.reset(); \
    uint16_t startPC = dbg.PC(); \
    dbg.P().flag_name = flag_name; \
    cpu.step(); \
    if (flag_name == val) { \
        REQUIRE(dbg.PC() == (startPC + rel)); \
    } else { \
        REQUIRE(dbg.PC() == (startPC + 2)); \
    }

