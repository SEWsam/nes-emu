#include <NES.hpp>

#include <debug/Debugger.hpp>

NES::NES() : cpu{bus.cbus}, bus{cpu, ppu, ram, vram, cart}
{
    cpu.reset();
    cart.loadRom("./zelda.nes");
    return;
}

void NES::execute()
{
    cpu.step();
}