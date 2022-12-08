#include <NES.hpp>

#include <debug/Debugger.hpp>

#include <iostream>

NES::NES() : cpu{bus.cbus}, bus{cpu, ppu, ram, vram, *cart}
{
}

void NES::init()
{
    if (cart)
    {
        debugger.attach(cpu);
        cpu.reset();
        debugger.PC() = 0xc001;
    }
    throw std::runtime_error("No Cartridge loaded");
}

void NES::loadCartridge(fs::path romPath)
{
    cart = std::make_unique<Cartridge>(romPath);
    init();
}

void NES::execute()
{
    cpu.step();
}