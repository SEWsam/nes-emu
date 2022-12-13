#include <NES.hpp>

#include <debug/Debugger.hpp>
#include <Cartridge.hpp>
#include <Bus.hpp>

#include <loguru.hpp>

#include <iostream>

NES::NES() : ram()
{
}

bool NES::init()
{
    if (!cart)
    {
        return false;
    }

    bus = std::make_shared<Bus>(cpu, ppu, ram, vram, cart);
    cpu.attachBus(bus->cbus);
    debugger.attach(cpu);
    cpu.reset();
    LOG_F(INFO, "NES Initialized!");
    return true;
}

void NES::loadCartridge(fs::path romPath)
{
    cart = std::make_shared<Cartridge>(romPath);
}

void NES::execute()
{
    cpu.step();
}