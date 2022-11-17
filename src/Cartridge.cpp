#include <Cartridge.hpp>

#include <iostream>
#include <fstream>

#include <kaitai/kaitaistream.h>
#include <ROMParsers/ines.h>

Cartridge::Cartridge()
{
    std::ifstream romFile{"./zelda.nes", std::ifstream::binary};
    kaitai::kstream ks{&romFile};

    ines_t data{&ks};

    std::cout << data.prg_rom() << '\n';

}