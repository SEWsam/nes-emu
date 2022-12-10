/**
 * @file CPU_test.cpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief Tests for CPU class
 * @version 0.1
 * @date 2022-10-05
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>

// project
#include <CPU.hpp>
#include <base.hpp>
#include <debug/Debugger.hpp>
#include <Opcode.hpp>
#include <MemMap.hpp>
#include <Bus.hpp>
#include <PPU.hpp>

#include "instruction_helper.hpp"

// std
#include <vector>
#include <memory>



TEST_CASE("The emulated CPU generates valid results for each instruction", "[CPU]") {
    RAM ram{};
    VRAM vram{};
    std::shared_ptr<Cartridge> cart = std::make_shared<Cartridge>("./nestest.nes");
    std::shared_ptr<Bus> bus;
    CPU cpu{};
    PPU ppu{};
    CPUDebugger dbg{cpu};
    bus = std::make_shared<Bus>(cpu, ppu, ram, vram, cart);
    cpu.attachBus(bus->cbus);

    SECTION("ADC (Immediate)") {
        int8_t A = GENERATE(range(0, 255));
        int8_t val = GENERATE(range(0, 255));
        uint8_t C = GENERATE(range(0, 1));

        int8_t res = A + val + nth_bit(C, 0);

        auto prog = program(0x69, (uint8_t)val);
        cpu.load(prog);
        cpu.reset();

        dbg.A() = (uint8_t)A;
        dbg.P().C = C;

        cpu.step();

        REQUIRE((uint8_t)dbg.A() == (uint8_t)res);
    }

    SECTION("AND (IMMEDIATE)") {

        // generation
        auto operand = GENERATE(take(50, random(0, 255)));
        auto A = GENERATE(take(1, random(0, 255)));

        // setup
        auto prog = program(0x29, operand);
        cpu.load(prog);
        cpu.reset();

        dbg.A() = A;


        cpu.step();
        REQUIRE((int)dbg.A() == (A & operand));  // result == A & imm
        REQUIRE((int)dbg.P().Z == (dbg.A() == 0)); // P.Z == 1 -> if result == 0
        REQUIRE((int)dbg.P().N == (nth_bit(dbg.A(), 7))); // P.N == 1 -> if result is signed (7th bit)
    }

    SECTION("ASL (ACCUMULATOR)") {
        // generation
        uint8_t A = GENERATE(take(50, random(0, 255)));

        // setup
        auto prog = program(0x0a);
        cpu.load(prog);
        cpu.reset();

        dbg.A() = A;

        cpu.step();
        REQUIRE(dbg.A() == ((A << 1) & 0xff));  // result == A << 1, truncated to 8 bits. (x & 0xff)
        REQUIRE(dbg.P().C == nth_bit(A, 7));  // C == 7th bit of original A value.
        REQUIRE(dbg.P().Z == (dbg.A() == 0));  // Z == 1 -> if result == 0
        REQUIRE(dbg.P().N == nth_bit(dbg.A(), 7));  // N == 1 -> if result is signed (7th bit)
    }

    SECTION("BCC (RELATIVE)") {
        BRANCH_TEST(0x90, C, 0);
    }

    SECTION("BCS (RELATIVE)") {
        BRANCH_TEST(0xb0, C, 1);
    }
    
    SECTION("BEQ (RELATIVE)") {
        BRANCH_TEST(0xf0, Z, 1);
    }

    SECTION("BIT (ZeroPage)") {
        auto addr = GENERATE(take(50, random(0, 255)));
        auto val = GENERATE(take(1, random(0, 255)));
        auto A_mask = GENERATE(take(1, random(1, 255)));

        auto prog = program(0x24, addr);
        cpu.load(prog);
        cpu.reset();

        dbg.memWrite(addr, val);
        dbg.A() = A_mask;

        cpu.step();
        REQUIRE(dbg.A() == A_mask);  // value is not kept
        REQUIRE(dbg.P().Z == ((A_mask & val) == 0));  // Z == 1 -> if A & operand is 0
        REQUIRE(dbg.P().V == nth_bit(val, 6));  // V = 6th bit of val
        REQUIRE(dbg.P().N == nth_bit(val, 7));  // N = 7th bit of val
    }

    SECTION("BMI (RELATIVE)") {
        BRANCH_TEST(0x30, N, 1);
    }
    
    SECTION("BNE (RELATIVE)") {
        BRANCH_TEST(0xd0, Z, 0);
    }

    SECTION("BPL (RELATIVE)") {
        BRANCH_TEST(0x10, N, 0);
    }

    SECTION("BRK (Implied)") {
        uint16_t irqvec = 0x8eef;
        uint8_t praw = GENERATE(range(0, 255));

        dbg.debugReset();
        dbg.memWrite16(CpuMemory::irqVector, irqvec);
        dbg.P().raw = praw;

        dbg.executeInstruction(0x00);

        REQUIRE(dbg.PC() == irqvec);
        REQUIRE(dbg.sPop8() == praw);
        REQUIRE(dbg.P().B == 1);
    }

    SECTION("BVC (RELATIVE)") {
        BRANCH_TEST(0x50, V, 0);
    }

    SECTION("BVS (RELATIVE)") {
        BRANCH_TEST(0x70, V, 1);
    }

    SECTION("CLC (Implied)") {
        auto prog = program(0x18);
        cpu.load(prog);
        cpu.reset();
        cpu.step();

        REQUIRE(dbg.P().C == 0);
    }
    
    SECTION("CLD (Implied)") {
        auto prog = program(0x18);
        cpu.load(prog);
        cpu.reset();
        cpu.step();

        REQUIRE(dbg.P().D == 0);
    }

    SECTION("CLI (Implied)") {
        auto prog = program(0x58);
        cpu.load(prog);
        cpu.reset();
        cpu.step();

        REQUIRE(dbg.P().I == 0);
    }

    SECTION("CLV (Implied)") {
        auto prog = program(0xb8);
        cpu.load(prog);
        cpu.reset();
        cpu.step();

        REQUIRE(dbg.P().V == 0);
    }

    SECTION("CMP (Immediate)") {
        auto A = GENERATE(range(0, 255));
        auto val = GENERATE(range(0, 255));
        
        const uint8_t res = A - val;

        auto prog = program(0xc9, val);
        cpu.load(prog);
        cpu.reset();

        dbg.A() = A;

        cpu.step();

        if (A >= val)
        {
            REQUIRE(dbg.P().C == 1);
        }
        if (A == val)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(res, 7))
        {
            REQUIRE(dbg.P().N == 1);
        }
    }

    SECTION("CPX (Immediate)") {
        auto X = GENERATE(range(0, 255));
        auto val = GENERATE(range(0, 255));

        const uint8_t res = X - val;

        auto prog = program(0xe0, val);
        cpu.load(prog);
        cpu.reset();

        dbg.X() = X;

        cpu.step();

        if (X >= val)
        {
            REQUIRE(dbg.P().C == 1);
        }
        if (X == val)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(res, 7))
        {
            REQUIRE(dbg.P().N == 1);
        }
    }

    SECTION("CPY (Immediate)") {
        auto Y = GENERATE(range(0, 255));
        auto val = GENERATE(range(0, 255));

        const uint8_t res = Y - val;

        auto prog = program(0xc0, val);
        cpu.load(prog);
        cpu.reset();

        dbg.Y() = Y;

        cpu.step();

        if (Y >= val)
        {
            REQUIRE(dbg.P().C == 1);
        }
        if (Y == val)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(res, 7))
        {
            REQUIRE(dbg.P().N == 1);
        }
    }

    SECTION("DEC (ZeroPage)") {
        uint8_t addr = GENERATE(range(0, 255));
        auto val = GENERATE(range(0, 255));

        const uint8_t res = val - 1;

        auto prog = program(0xc6, addr);
        cpu.load(prog);
        cpu.reset();

        dbg.memWrite(addr, val);
        
        cpu.step();

        if (res == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(res, 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.memRead(addr) == res);
    }

    SECTION("DEX (Implied)") {
        uint8_t X = GENERATE(range(0, 255));

        auto prog = program(0xca);
        cpu.load(prog);
        cpu.reset();

        dbg.X() = X;

        cpu.step();

        if (dbg.X() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.X(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.X() == (uint8_t)(X - 1));
    }

    SECTION("DEY (Implied)") {
        uint8_t Y = GENERATE(range(0, 255));

        auto prog = program(0x88);
        cpu.load(prog);
        cpu.reset();

        dbg.Y() = Y;

        cpu.step();

        if (dbg.Y() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.Y(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.Y() == (uint8_t)(Y - 1));
    }

    SECTION("EOR (Immediate)") {
        uint8_t A = GENERATE(range(0, 255));
        uint8_t val = GENERATE(range(0, 255));
        
        auto prog = program(0x49, val);
        cpu.load(prog);
        cpu.reset();

        dbg.A() = A;

        cpu.step();

        REQUIRE(dbg.A() == (A ^ val));
    }

    SECTION("INC (ZeroPage)") {
        uint8_t val = GENERATE(range(0, 255));

        // auto prog = program(0xe6, 0x0001);
        // cpu.load(prog);
        // cpu.reset();
        dbg.debugReset();

        dbg.memWrite(0x0001, val);

        // cpu.step();
        dbg.executeInstruction(0xe6, 0x0001);

        REQUIRE(dbg.memRead(0x0001) == (val + 1));

    }

    SECTION("INX (Implied)") {
        uint8_t X = GENERATE(range(0, 255));

        dbg.debugReset();

        dbg.X() = X;

        dbg.executeInstruction(0xe8);

        if (dbg.X() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.X(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.X() == (X + 1));
    }

    SECTION("INX (Implied)") {
        uint8_t Y = GENERATE(range(0, 255));

        dbg.debugReset();

        dbg.Y() = Y;

        dbg.executeInstruction(0xc8);

        if (dbg.Y() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.Y(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.Y() == (Y + 1));
    }

    SECTION("JMP (Absolute)") {
        uint16_t addr = GENERATE(range(0x8000, (int)(CpuMemory::progRomEnd - 1)));

        dbg.debugReset();

        dbg.executeInstruction(0x4c, addr);

        REQUIRE(dbg.PC() == addr);
    }
    
    SECTION("JSR (Absolute)") {
        uint16_t addr = GENERATE(range(0x8000, (int)(CpuMemory::progRomEnd - 1)));

        dbg.debugReset();
        auto PC = dbg.PC();
        dbg.executeInstruction(0x20, addr);
        
        REQUIRE(dbg.PC() == addr);
        REQUIRE(dbg.sPop16() == (PC + 2));
    }

    SECTION("LDA (Immediate)") {
        uint8_t val = GENERATE(range(0, 255));

        dbg.debugReset();
        
        dbg.executeInstruction(0xa9, val);

        if (dbg.A() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.A(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.A() == val);
    }

    SECTION("LDX (Immediate)") {
        uint8_t val = GENERATE(range(0, 255));

        dbg.debugReset();
        
        dbg.executeInstruction(0xa2, val);

        if (dbg.X() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.X(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.X() == val);
    }

    SECTION("LDY (Immediate)") {
        uint8_t val = GENERATE(range(0, 255));

        dbg.debugReset();
        
        dbg.executeInstruction(0xa0, val);

        if (dbg.Y() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.Y(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.Y() == val);
    }

    SECTION("LSR (Accumulator)") {
        uint8_t A = GENERATE(range(0, 255));
        auto old_bit = nth_bit(A, 0);

        dbg.debugReset();

        dbg.A() = A;

        dbg.executeInstruction(0x4a);

        REQUIRE(dbg.P().C == old_bit);
        if (dbg.A() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.A(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.A() == (A >> 1));
    }

    SECTION("ORA (Immediate)") {
        uint8_t A = GENERATE(range(0, 255));
        uint8_t val = GENERATE(range(0, 255));

        dbg.debugReset();
        dbg.A() = A;

        dbg.executeInstruction(0x09, val);

        if (dbg.A() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.A(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.A() == (A | val));
    }

    SECTION("PHA (Accumulator)") {
        uint8_t A = GENERATE(range(0, 255));

        auto prog = program(0x48);
        cpu.load(prog);
        cpu.reset();

        dbg.A() = A;

        cpu.step();

        REQUIRE(dbg.sPop8() == A);
    }

    SECTION("PHP (Implied)") {
        uint8_t P = GENERATE(range(0, 255));

        auto prog = program(0x08);
        cpu.load(prog);
        cpu.reset();

        dbg.P().raw = P;

        cpu.step();

        REQUIRE(dbg.sPop8() == P);
    }

    SECTION("PLA (Implied)") {
        uint8_t val = GENERATE(range(0, 255));

        auto prog = program(0x68);
        cpu.load(prog);
        cpu.reset();

        dbg.sPush8(val);

        cpu.step();

        if (val == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(val, 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.A() == val);
    }

    SECTION("PLP (Implied)") {
        uint8_t val = GENERATE(range(0, 255));

        auto prog = program(0x28);
        cpu.load(prog);
        cpu.reset();

        dbg.sPush8(val);

        cpu.step();

        REQUIRE(dbg.P().C == (int)nth_bit(val, 0));
        REQUIRE(dbg.P().Z == (int)nth_bit(val, 1));
        REQUIRE(dbg.P().I == (int)nth_bit(val, 2));
        REQUIRE(dbg.P().D == (int)nth_bit(val, 3));
        REQUIRE(dbg.P().B == (int)nth_bit(val, 4));
        REQUIRE(dbg.P()._ == (int)nth_bit(val, 5));
        REQUIRE(dbg.P().V == (int)nth_bit(val, 6));
        REQUIRE(dbg.P().N == (int)nth_bit(val, 7));
    }

    SECTION("ROL (Accumulator)") {
        uint8_t A = GENERATE(range(0, 255));
        uint8_t C = GENERATE(range(0, 1));

        uint8_t bit7 = nth_bit(A, 7);

        auto prog = program(0x2a);
        cpu.load(prog);
        cpu.reset();

        dbg.A() = A;
        dbg.P().C = C;

        cpu.step();

        if (dbg.A() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.A(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.P().C == bit7);
        REQUIRE(dbg.A() == (uint8_t)(A << 1 | C));
    }
    
    SECTION("ROR (Accumulator)") {
        uint8_t A = GENERATE(range(0, 255));
        uint8_t C = GENERATE(range(0, 1));

        uint8_t bit0 = nth_bit(A, 0);

        auto prog = program(0x6a);
        cpu.load(prog);
        cpu.reset();

        dbg.A() = A;
        dbg.P().C = C;

        cpu.step();

        if (dbg.A() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.A(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.P().C == bit0);
        REQUIRE(dbg.A() == (uint8_t)(A >> 1 | (C << 7)));
    }

    SECTION("RTI (Implied)") {
        uint8_t P = GENERATE(range(0, 255));
        uint16_t PC = GENERATE(take(50, random(CpuMemory::progRomBase + 2, (int)(CpuMemory::progRomEnd - 1))));

        auto prog = program(0x40);
        cpu.load(prog);
        cpu.reset();

        dbg.sPush16(PC);
        dbg.sPush8(P);

        cpu.step();

        REQUIRE(dbg.PC() == PC);
        REQUIRE(dbg.P().raw == P);
    }

    SECTION("RTS (Implied)") {
        uint16_t PC = GENERATE(take(50, random(CpuMemory::progRomBase + 2, (int)(CpuMemory::progRomEnd - 1))));

        auto prog = program(0x60);
        cpu.load(prog);
        cpu.reset();

        dbg.sPush16(PC);

        cpu.step();

        REQUIRE(dbg.PC() == PC - 1);
    }

    SECTION("SBC (Immediate)") {
        int8_t A = GENERATE(range(0, 255));
        int8_t val = GENERATE(range(0, 255));
        uint8_t C = GENERATE(range(0, 1));

        int8_t res = A - val - nth_bit(~C, 0);

        auto prog = program(0xe9, (uint8_t)val);
        cpu.load(prog);
        cpu.reset();

        dbg.A() = (uint8_t)A;
        dbg.P().C = C;

        cpu.step();

        REQUIRE((uint8_t)dbg.A() == (uint8_t)res);
    }

    SECTION("SEC (Implied)") {
        auto prog = program(0x38);
        cpu.load(prog);
        cpu.reset();
        cpu.step();
        REQUIRE(dbg.P().C == 1);
    }

    SECTION("SED (Implied)") {
        auto prog = program(0xf8);
        cpu.load(prog);
        cpu.reset();
        cpu.step();
        REQUIRE(dbg.P().D == 1);
    }

    SECTION("SEI (Implied)") {
        auto prog = program(0x78);
        cpu.load(prog);
        cpu.reset();
        cpu.step();
        REQUIRE(dbg.P().I == 1);
    }

    SECTION("STA (ZeroPage)") {
        auto addr = GENERATE(range(0, 255));
        auto A = GENERATE(range(0, 255));

        auto prog = program(0x85, addr);
        cpu.load(prog);
        cpu.reset();

        dbg.A() = A;

        cpu.step();

        REQUIRE(dbg.memRead(addr) == A);
    }

    SECTION("STX (ZeroPage)") {
        auto addr = GENERATE(range(0, 255));
        auto X = GENERATE(range(0, 255));

        auto prog = program(0x86, addr);
        cpu.load(prog);
        cpu.reset();

        dbg.X() = X;

        cpu.step();

        REQUIRE(dbg.memRead(addr) == X);
    }

    SECTION("STY (ZeroPage)") {
        auto addr = GENERATE(range(0, 255));
        auto Y = GENERATE(range(0, 255));

        auto prog = program(0x84, addr);
        cpu.load(prog);
        cpu.reset();

        dbg.Y() = Y;

        cpu.step();

        REQUIRE(dbg.memRead(addr) == Y);
    }

    SECTION("TAX (Implied)") {
        auto A = GENERATE(range(0, 255));

        auto prog = program(0xaa);
        cpu.load(prog);
        cpu.reset();

        dbg.A() = A;

        cpu.step();

        if (dbg.X() == 0) 
        {
            REQUIRE(dbg.P().Z == 1);
        }

        if (nth_bit(dbg.X(), 7)) 
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.X() == A);
    }

    SECTION("TAY (Implied)") {
        auto A = GENERATE(range(0, 255));

        auto prog = program(0xa8);
        cpu.load(prog);
        cpu.reset();

        dbg.A() = A;

        cpu.step();

        if (dbg.Y() == 0) 
        {
            REQUIRE(dbg.P().Z == 1);
        }

        if (nth_bit(dbg.Y(), 7)) 
        {
            REQUIRE(dbg.P().N == 1);
        }
        REQUIRE(dbg.Y() == A);
    }

    SECTION("TSX (Implied)") {
        auto SP = GENERATE(range(0x00, 0xff));

        auto prog = program(0xba);
        cpu.load(prog);
        cpu.reset();

        dbg.SP() = SP;

        cpu.step();

        if (dbg.X() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.X(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.X() == SP);
    }

    SECTION("TXA (Implied)") {
        auto X = GENERATE(range(0, 255));
        
        auto prog = program(0x8a);
        cpu.load(prog);
        cpu.reset();

        dbg.X() = X;

        cpu.step();

        if (dbg.A() == 0)
        {
            REQUIRE(dbg.P().Z == 1);
        }
        if (nth_bit(dbg.A(), 7))
        {
            REQUIRE(dbg.P().N == 1);
        }

        REQUIRE(dbg.A() == X);
    }

    SECTION("TXS (Implied)") {
        auto X = GENERATE(range(0, 255));

        auto prog = program(0x9a);
        cpu.load(prog);
        cpu.reset();

        dbg.X() = X;

        cpu.step();

        REQUIRE(dbg.SP() == X);
    }

    SECTION("TYA (Implied)") {
        auto Y = GENERATE(range(0, 255));

        auto prog = program(0x98);
        cpu.load(prog);
        cpu.reset();

        dbg.Y() = Y;

        cpu.step();

        REQUIRE(dbg.A() == Y);
    }
}