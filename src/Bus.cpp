#include <Bus.hpp>

#include <MemMap.hpp>
#include <CPU.hpp>
#include <PPU.hpp>

#include <loguru.hpp>

#include <memory>

Bus::Bus(CPU& cpu, PPU& ppu, RAM& ram, VRAM& vram, const std::shared_ptr<Cartridge>& cart): cpu(&cpu), ppu(&ppu), cpuRAM(&ram), ppuVRAM(&vram), cartridge(cart)
{
    DLOG_F(INFO, "Constructing Bus @0x%x", this);
    DLOG_F(WARNING, "TODO: Log more construction info.");
}

uint8_t Bus::CBus::read(uint16_t addr)
{
    DLOG_F(INFO, "CPU Bus invoked: READ to address 0x%04x", addr);
    if (addr >= CpuMemory::expansionRomBase)
    {
        return bus->cartridge->cpuRead(addr);
    }
    else if (addr >= CpuMemory::cpuIoRegistersBase)
    {
        return bus->cpu->cpuRead(addr);
    }
    else if (addr >= CpuMemory::ppuIoRegistersBase)
    {
        return bus->ppu->cpuRead(addr);
    }

    return bus->cpuRAM->read(addr);
}

// TODO: Move all mirroring here
void Bus::CBus::write(uint16_t addr, uint8_t data)
{
    DLOG_F(INFO, "CPU Bus invoked: WRITE to address 0x%04x, data: 0x%02x", addr, data);
    if (addr >= CpuMemory::expansionRomBase)
    {
        bus->cartridge->cpuWrite(addr, data);
    }
    else if (addr >= CpuMemory::cpuIoRegistersBase)
    {
        bus->cpu->cpuWrite(addr, data);
    }
    else if (addr >= CpuMemory::ppuIoRegistersBase)
    {
        bus->ppu->cpuWrite(addr, data);
    }

    bus->cpuRAM->write(addr, data);
}

uint8_t Bus::PBus::read(uint16_t addr)
{
    DLOG_F(INFO, "PPU Bus invoked: READ to address 0x%04x", addr);
    addr %= PpuMemory::ppuMemorySize;
    if (addr >=PpuMemory::vRamBase)
    {
        return bus->ppu->ppuRead(addr);
    }

    return bus->cartridge->ppuRead(addr);
}

void Bus::PBus::write(uint16_t addr, uint8_t data)
{
    DLOG_F(INFO, "PPU Bus invoked: WRITE to address 0x%04x, data: 0x%02x", addr, data);
    addr %= PpuMemory::ppuMemorySize;
    if (addr >=PpuMemory::vRamBase)
    {
        bus->ppu->ppuWrite(addr, data);
    }

    bus->cartridge->ppuWrite(addr, data);
}