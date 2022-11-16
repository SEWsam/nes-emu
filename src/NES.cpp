#include <NES.hpp>

#include <debug/Debugger.hpp>

NES::NES() : cpu{bus.cbus}, bus{cpu, ppu, ram, vram, cart}
{
    cpu.reset();
    return;
}

void NES::execute()
{
    cpu.step();
}