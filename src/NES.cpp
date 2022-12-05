#include <NES.hpp>

#include <debug/Debugger.hpp>

#include <iostream>

NES::NES() : cpu{bus.cbus}, bus{cpu, ppu, ram, vram, cart}
{
    cart.loadRom("./nestest.nes");
    cpu.reset();
    debugger.attach(cpu);
    // TODO: Problem - need to create basic mapper, upper bank not available 
    debugger.PC() = 0xc001;
    return;
}

void NES::execute()
{
    std::cout << debugger.disassemble() << '\n';
    cpu.step();
    //debugger.printRegisters();
}