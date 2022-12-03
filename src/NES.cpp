#include <NES.hpp>

#include <debug/Debugger.hpp>

#include <iostream>

NES::NES() : cpu{bus.cbus}, bus{cpu, ppu, ram, vram, cart}
{
    cart.loadRom("./zelda.nes");
    cpu.reset();
    debugger.attach(cpu);
    return;
}

void NES::execute()
{
    std::cout << debugger.disassemble() << '\n';
    cpu.step();
    //debugger.printRegisters();

    if (debugger.PC() > 0xc05a)
    {
        stop = true;
    }
}