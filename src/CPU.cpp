/**
 * @file CPU.cpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief CPU class implementation
 * @version 0.1
 * @date 2022-10-05
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#include <CPU.hpp>

#include <Opcode.hpp>
#include <util.hpp>

// std
#include <iostream>
#include <exception>
#include <vector>
#include <algorithm>


// inline flag calculation
namespace {
    /**
     * @brief Calculate if value is zero
     * 
     * @param val Value to check if zero
     * @return bool: true if zero false if not  
     */
    inline bool checkZero(uint8_t val)
    {
        if (val == 0)
        {
            return true;
        }

        return false; 
    }

    /**
     * @brief Calculate if value is negative
     * 
     * @param val Value to check if negative (virtual sign bit) 
     * @return bool: true if negative false if not 
     */
    inline bool checkNegative(uint8_t val)
    {
        if (nth_bit(val, 7))
        {
            return true;
        }

        return false;
    }

    /**
     * @brief Calculate if carry occured
     * 
     * @param val Value to check if carry occured on
     * @return bool: true if carry occured false if not 
     */
    inline bool checkCarry(uint16_t val)
    {
        return (val & 0xFF00) != 0;
    }

    // force error if val is cast to uint16_t: need 16-bit value to compute carry
    template <class T>
    inline bool checkCarry(T) = delete;


    /**
     * @brief Check if overflow occured in operation between two numbers
     * 
     * @param a 1st operand 
     * @param b 2nd operand
     * @param r result of operation
     * @return bool: true if overflow occured false if not
     */
    inline bool checkOverflow(uint8_t a, uint8_t b, uint16_t r)
    {
        // https://github.com/amaiorano/nes-emu/blob/6e4e446d8eee923de48db6e2a2c800b38dfb333e/src/Cpu.cpp#L53
        // With r = a + b, overflow occurs if both a and b are negative and r is positive,
        // or both a and b are positive and r is negative. Looking at sign bits of a, b, r,
        // overflow occurs when 0 0 1 or 1 1 0, so we can use simple xor logic to figure it out.
        return (static_cast<uint16_t>(a) ^ r) & (static_cast<uint16_t>(b) ^ r) & 0x0080;
    }

    // force error if result is cast to uint16_t: need 16-bit result to compute overflow
    template <class T>
    inline bool checkOverflow(uint8_t a, uint8_t b, T r) = delete;

}

/**
 * @brief Read 8-bit value at an address in the emulated CPU's memory array
 * 
 * @param addr 16-bit address/index to read memory from
 * @return uint8_t: 8-bit value at memory address
 */
uint8_t CPU::memRead(uint16_t addr)
{
    return memory[addr];
}

/**
 * @brief Read 16-bit value at an address in the emulated CPU's memory array
 * 
 * @param addr 16-bit address/index to read memory from
 * @return uint16_t: 16-bit value starting at memory address
 */
uint16_t CPU::memRead16(uint16_t addr)
{
    // if the 16 bit val at addr is 0x2543

    // this is 43
    uint16_t leastSigByte = memRead(addr);
    // this is 25
    uint16_t mostSigByte = memRead(addr + 1);

    // for my dumbass:
    // why is the left side (of the literal value) most significant?
    // Because of how binary works:
    // 8 bit example:
    // 2^7 <- 2^0
    // 1 ...   1
    // the left most "1" is more valuable (more significant) than the rightmost 1.
    return (mostSigByte << 8) | leastSigByte;
}

/**
 * @brief Write 8-bit value to an address in the emulated CPU's memory array
 * 
 * @param addr 16-bit memory address/index to write to
 * @param data 8-bit value to write to provided address 
 */
void CPU::memWrite(uint16_t addr, uint8_t data)
{
    memory[addr] = data;
}

/**
 * @brief Write 16-bit value to an address in the emulated CPU's memory array
 * 
 * @param addr 16-bit memory address/index to write to 
 * @param data 16-bit value to write to provided address 
 */
void CPU::memWrite16(uint16_t addr, uint16_t data)
{
    uint8_t leastSigByte = (data & 0xff);
    uint8_t mostSigByte = (data >> 8);
    memWrite(addr, leastSigByte);
    memWrite(addr + 1, mostSigByte);
}

/**
 * @brief automatically read value from Accumulator or operand when applicable
 * 
 * @return uint8_t 8-bit value
 */
uint8_t CPU::genericRead()
{
    if (currentOpcode.mode == AddressingMode::Accumulator)
    {
        return A;
    }
    else
    {
        return memRead(getOperandAddr(currentOpcode.mode));
    }
}

// branch or jump
uint16_t CPU::genericRead16()
{

}

/**
 * @brief Automatically write 8-bit value to Accumulator or memory at operand address when applicable
 * 
 * @param data 8-bit data to write
 */
void CPU::genericWrite(uint8_t data)
{
    if (currentOpcode.mode == AddressingMode::Accumulator)
    {
        A = data;
    }
    else
    {
        memWrite(getOperandAddr(currentOpcode.mode), data);
    }
}

/**
 * @brief Push 8-bit value onto stack
 * 
 * @param val 8-bit value to push onto stack
 */
void CPU::sPush8(uint8_t val)
{
    // use var for stack base? (0x0100)
    memWrite(0x0100 + SP--, val);
}

/**
 * @brief Push 16-bit value onto stack
 * 
 * @param val 16-bit value to push onto stack
 */
void CPU::sPush16(uint16_t val)
{
    sPush8((val >> 8));
    sPush8((val & 0xff));
}

/**
 * @brief Pop 8-bit value from stack
 * 
 * @return uint8_t: 8-bit value pulled from stack
 */
uint8_t CPU::sPop8()
{
    ++SP;
    return memRead(0x0100 + SP);
}

/**
 * @brief Pop 16-bit value from stack
 * 
 * @return uint16_t: 16-bit value pulled from stack
 */
uint16_t CPU::sPop16()
{
    uint8_t leastSigByte = sPop8();
    uint8_t mostSigByte = sPop8();
    return (mostSigByte << 8) | leastSigByte;
}

/**
 * @brief Get address of instruction operand in the emulated CPU's memory
 * 
 * @param mode Addressing mode of current instruction
 * @return uint16_t: 16-bit address of operand in memory
 */
uint16_t CPU::getOperandAddr(AddressingMode mode) 
{
    uint16_t imm = PC + 1;

    switch (mode)
    {
        // relative and immediate both return an immediate value
        case AddressingMode::Relative:
        case AddressingMode::Immediate: {
            return imm;
        }
        
        case AddressingMode::ZeroPage: {
            return (uint16_t)memRead(imm);
        }
        
        case AddressingMode::Absolute: {
            return memRead16(imm);
        }
        
        case AddressingMode::ZeroPage_X: {
            // todo: test this
            // implicit cast could cause some bullshit down the line.
            uint16_t base = (uint16_t)memRead(imm);
            uint16_t addr = base + X;
            return addr;
        }

        case AddressingMode::ZeroPage_Y: {
            uint16_t base = (uint16_t)memRead(imm);
            uint16_t addr = base + Y;
            return addr;
        }

        case AddressingMode::Absolute_X: {
            uint16_t base = memRead16(imm);
            uint16_t addr = base + X;
            return addr;
        }

        case AddressingMode::Absolute_Y: {
            uint16_t base = memRead16(imm);
            uint16_t addr = base + Y;
            return addr;
        }

        case AddressingMode::Indirect_X: {
            // more implicit casting...
            uint16_t base = memRead(imm);
            uint16_t ptr = base + X;

            uint16_t deref = memRead16(ptr);

            return deref;
        }

        case AddressingMode::Indirect_Y: {
            // more implicit casting...
            
            // ($01) -> $0001
            uint16_t ptr = memRead(imm);

            // $0001 -> val of $0001
            uint16_t deref = memRead16(ptr);

            // val of $0001 + Y -> final addr
            uint16_t addr = deref + Y;
            return addr;
        }

        default: 
            throw std::runtime_error("Unsupported/Unknown Addressing mode.");
            break;
    }
}

/**
 * @brief Reset emulated CPU state
 * 
 */
void CPU::reset()
{
    A = 0;
    X = 0;
    Y = 0;
    P.raw = 0;

    PC = memRead16(0xFFFC);
}

// todo: better container for program data
/**
 * @brief Load program code from vector into CPU memory
 * 
 * @param prog vector containing program code as 8-bit values
 */
void CPU::load(std::vector<uint8_t> prog)
{
    // todo: this shouldn't be fixed
    std::copy(prog.begin(), prog.end(), memory.begin() + 0x8000);
    memWrite16(0xFFFC, 0x8000);
}

/**
 * @brief Load program code from vector and start execution
 * 
 * @param prog vector containing program code as 8-bit values
 */
void CPU::loadRun(std::vector<uint8_t> prog)
{
    load(prog);
    reset();
    run();
}

/**
 * @brief run: placeholder
 * 
 */
void CPU::run()
{
    return;
}

/**
 * @brief proceed to executing the next instruction
 * 
 */
void CPU::step() 
{
    execute();
    return;
}

/**
 * @brief Execute current instruction
 * 
 */
void CPU::execute()
{
    using namespace Instruction;
    // move to loop / run?
    currentOpcode = OpcodeTable[memRead(PC)];
    uint16_t nextPC = PC + currentOpcode.len;
    bool branched = false;

    switch (currentOpcode.name) 
    {
        case AND: { 
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            A = A & memRead(opaddr);
            
            P.Z = checkZero(A);
            P.N = checkNegative(A);
            break;
        }

        case ASL: {
            auto operand = genericRead();
            P.C = nth_bit(operand, 7);

            operand <<= 1;
            genericWrite(operand);

            P.Z = checkZero(operand);
            P.N = checkNegative(operand);
            break;
        }

        case BCC: {
            // todo: branch instructions - advance cycles properly.
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            if (P.C == 0)
            {
                nextPC = PC + memRead(opaddr);
            }
            break;
        }

        case BCS: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            if (P.C == 1)
            {
                nextPC = PC + memRead(opaddr);
            }
            break;
        }

        case BEQ: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            if (P.Z == 1)
            {
                nextPC = PC + memRead(opaddr);
            }
            break;
        }

        case BIT: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            const auto operand = memRead(opaddr);

            P.Z = (A & operand) == 0;
            P.V = nth_bit(operand, 6);
            P.N = nth_bit(operand, 7);
            break;
        }

        case BMI: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            if (P.N == 1)
            {
                nextPC = PC + memRead(opaddr);
            }
            break;
        }

        case BNE: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            if (P.Z == 0)
            {
                nextPC = PC + memRead(opaddr);
            }
            break;
        }

        case BPL: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            if (P.N == 0)
            {
                nextPC = PC + memRead(opaddr);
            }
            break;
        }

        case BVC: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            if (P.V == 0)
            {
                nextPC = PC + memRead(opaddr);
            }
            break;
        }

        case BVS: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            if (P.V == 1)
            {
                nextPC = PC + memRead(opaddr);
            }
            break;
        }

        case CLC: {
            P.C = 0;
            break;
        }

        case CLD: {
            P.D = 0;
            break;
        }

        case CLI: {
            P.I = 0;
            break;
        }

        case CLV: {
            P.V = 0;
            break;
        }

        case CMP: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            const uint8_t op = memRead(opaddr);
            const uint8_t res = A - op;

            P.C = (A >= op);
            P.Z = checkZero(res);
            
            P.N = checkNegative(res);
            break;
        }

        case CPX: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            const uint8_t op = memRead(opaddr);
            const uint8_t res = X - op;

            P.C = (X >= op);
            P.Z = checkZero(res);
            P.N = checkNegative(res);
            break;
        }
        
        case CPY: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            const uint8_t op = memRead(opaddr);
            const uint8_t res = Y - op;

            P.C = (Y >= op);
            P.Z = checkZero(res);
            P.N = checkNegative(res);
            break;
        }

        case DEC: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            const uint8_t op = memRead(opaddr);
            const uint8_t res = op - 1;

            memWrite(opaddr, res);

            P.Z = checkZero(res);
            P.N = checkNegative(res);
            break;
        }

        case DEX: {
            X -= 1;
            P.Z = checkZero(X);
            P.N = checkNegative(X);
            break;
        }

        case DEY: {
            Y -= 1;
            P.Z = checkZero(Y);
            P.N = checkNegative(Y);
            break;
        }

        case EOR: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            const uint8_t op = memRead(opaddr);
            
            A ^= op;

            P.Z = checkZero(A);
            P.N = checkNegative(A);
            break;
        }

        case INC: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            const uint8_t op = memRead(opaddr);
            const uint8_t res = op + 1;

            memWrite(opaddr, res);

            P.Z = checkZero(res);
            P.N = checkNegative(res);
            break;
        }

        case INX: {
            X += 1;
            P.Z = checkZero(X);
            P.N = checkNegative(X);
            break;
        }
        
        case INY: {
            Y += 1;
            P.Z = checkZero(Y);
            P.N = checkNegative(Y);
            break;
        }

        case JMP: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            nextPC = memRead16(opaddr);
            break;
        }

        case JSR: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            // bug prone?
            SP = PC - 1;
            nextPC = memRead16(opaddr); 
            break;
        }

        case LDA: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            A = memRead(opaddr);
            P.Z = checkZero(A);
            P.N = checkNegative(A);
            break;
        }

        case LDX: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            X = memRead(opaddr);
            P.Z = checkZero(X);
            P.N = checkNegative(X);
            break;
        }
        
        case LDY: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            Y = memRead(opaddr);
            P.Z = checkZero(Y);
            P.N = checkNegative(Y);
            break;
        }

        case LSR: {
            auto operand = genericRead();
            P.C = nth_bit(operand, 0);

            operand >>= 1;
            genericWrite(operand);

            P.Z = checkZero(operand);
            break;
        }

        case NOP: {
            // me when
            break;
        }

        case ORA: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            A |= memRead(opaddr);
            P.Z = checkZero(A);
            P.N = checkNegative(A);
            break;
        }

        case PHA: {
            sPush8(A);
            break;
        }

        case PHP: {
            sPush8(P.raw);
            break;
        }

        case PLA: {
            A = sPop8();
            break;
        }

        case PLP: {
            P.raw = sPop8();
            break;
        }

        case ROL: {
            auto op = genericRead();
            auto carry = nth_bit(op, 7);
            uint16_t res = (static_cast<uint16_t>(op) << 1 | static_cast<uint16_t>(P.C));

            P.C = carry;
            P.Z = checkZero(res);
            P.N = checkNegative(res);

            genericWrite(static_cast<uint8_t>(res));
            break;
        }

        case ROR: {
            auto op = genericRead();
            auto carry = nth_bit(op, 0);
            uint8_t res = (op >> 1) | (P.C << 7);

            P.C = carry;
            P.Z = checkZero(res);
            P.N = checkNegative(res);

            genericWrite(res);
            break;
        }

        case RTI: {
            P.raw = sPop8();
            nextPC = sPop16();
            break;
        }

        case RTS: {
            nextPC = sPop16() - 1;
            break;
        }

        case SBC: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            const auto val = memRead(opaddr) ^ 0xFF;

            const uint16_t res = static_cast<uint16_t>(A) + static_cast<uint16_t>(val) + static_cast<uint16_t>(P.C);
            P.N = checkNegative(res);
            P.Z = checkZero(res);
            P.C = checkCarry(res);
            P.V = checkOverflow(A, val, res);
            A = static_cast<uint8_t>(res);
            break;
        }

        case SEC: {
            P.C = 1;
            break;
        }

        case SED: {
            P.D = 1;
            break;
        }
        
        case SEI: {
            P.I = 1;
            break;
        }

        case STA: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            memWrite(opaddr, A);
            break;
        }

        case STX: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            memWrite(opaddr, X);
            break;
        }

        case STY: {
            const auto opaddr = getOperandAddr(currentOpcode.mode);
            memWrite(opaddr, Y);
            break;
        }

        case TAX: {
            X = A;
            P.Z = checkZero(X);
            P.N = checkNegative(X);
            break;
        }

        case TAY: {
            Y = A;
            P.Z = checkZero(Y);
            P.N = checkNegative(Y);
            break;
        }

        case TSX: {
            X = SP;
            P.Z = checkZero(X);
            P.N = checkNegative(X);
            break;
        }

        case TXA: {
            A = X;
            P.Z = checkZero(A);
            P.N = checkNegative(A);
            break;
        }

        case TXS: {
            SP = X;
            break;
        }

        case TYA: {
            A = Y;
            P.Z = checkZero(A);
            P.N = checkNegative(A);
            break;
        }


        default:
            throw std::runtime_error("Unimplemented instruction.");
            break;
    }

    // todo: is this right?
    if (!branched)
    {
        PC = nextPC;
    }
}
