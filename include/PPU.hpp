/**
 * @file PPU.hpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2022-11-04
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once

#include <cstdint>

class PPU
{
public:
    uint8_t ioRead(uint16_t addr);
    void ioWrite(uint16_t addr, uint8_t data);
};