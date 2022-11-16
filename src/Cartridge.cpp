#include <Cartridge.hpp>

#include <iostream>
#include <fstream>

#include <kaitai/kaitaistream.h>

Cartridge::Cartridge()
{
    std::ifstream romFile{"./zelda.nes", std::ifstream::binary};

}