#include <NES.hpp>

#include <debug/Debugger.hpp>

#include <iostream>

NES::NES() : cpu{bus->cbus}
{
}

void NES::init()
{
    if (cart)
    {
        bus = std::make_unique<Bus>(cpu, ppu, ram, vram, cart.get());
        debugger.attach(cpu);
        cpu.reset();
        debugger.PC() = 0xc001;
    }
    throw std::runtime_error("No Cartridge loaded");
}

void NES::loadCartridge(fs::path romPath)
{
    cart = std::make_shared<Cartridge>(romPath);
}

void NES::execute()
{
    cpu.step();
}