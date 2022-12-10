#include <NES.hpp>

#include <debug/Debugger.hpp>
#include <Cartridge.hpp>
#include <Bus.hpp>

#include <loguru.hpp>

#include <iostream>

NES::NES()
{
}

void NES::init()
{
    if (cart)
    {
        bus = std::make_shared<Bus>(cpu, ppu, ram, vram, cart);
        cpu.attachBus(bus->cbus);
        debugger.attach(cpu);
        cpu.reset();
        debugger.PC() = 0xc000;
        // problem: gets stuck reading code from outside cartridge
        LOG_F(INFO, "CPU Initialized!");
    }
    else
    {
        throw std::runtime_error("No Cartridge loaded");
    }
}

void NES::loadCartridge(fs::path romPath)
{
    cart = std::make_shared<Cartridge>(romPath);
}

void NES::execute()
{
    cpu.step();
}