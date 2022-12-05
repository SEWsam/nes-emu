#include <Bus.hpp>

#include <MemMap.hpp>
#include <CPU.hpp>
#include <PPU.hpp>


Bus::Bus(CPU& cpu, PPU& ppu, RAM& ram, VRAM& vram, Cartridge& cart): cpu(&cpu), ppu(&ppu), cpuRAM(&ram), ppuVRAM(&vram), cartridge(&cart)
{
    return;
}

uint8_t Bus::CBus::read(uint16_t addr)
{
    if (addr >= CpuMem::progRamBase)
    {
        return bus.cartridge->read(addr);
    }
    else if (addr >= CpuMem::cpuIoRegistersBase)
    {
        return bus.cpu->ioRead(addr);
    }
    else if (addr >= CpuMem::ppuIoRegistersBase)
    {
        return bus.ppu->ioRead(addr);
    }

    return bus.cpuRAM->read(addr);
}

void Bus::CBus::write(uint16_t addr, uint8_t data)
{
    if (addr >= CpuMem::progRamBase)
    {
        bus.cartridge->write(addr, data);
    }
    else if (addr >= CpuMem::cpuIoRegistersBase)
    {
        bus.cpu->ioWrite(addr, data);
    }
    else if (addr >= CpuMem::ppuIoRegistersBase)
    {
        bus.ppu->ioWrite(addr, data);
    }

    bus.cpuRAM->write(addr, data);
}