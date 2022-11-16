#include <Bus.hpp>

#include <MemMap.hpp>
#include <CPU.hpp>


Bus::Bus(CPU& cpu, PPU& ppu, RAM& ram, VRAM& vram, Cartridge& cart): cpu(&cpu), ppu(&ppu), cpuRAM(&ram), ppuVRAM(&vram), cartridge(&cart)
{
    return;
}

uint8_t Bus::CBus::read(uint16_t addr)
{
    if (addr < CpuMem::internalRamEnd)
    {
        return bus.cpuRAM->read(addr);
    }
}

void Bus::CBus::write(uint16_t addr, uint8_t data)
{
    bus.cpuRAM->write(addr, data);
}