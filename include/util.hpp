/**
 * @file util.hpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief Main utility objects, types, templates, and inline functions used across the project
 * @version 0.1
 * @date 2022-10-05
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once

#include <iostream>

/**
 * @brief Get value of bit at nth position in a number
 * 
 * @tparam T type of number/data
 * @param num number or data to get nth bit from
 * @param pos nth bit position
 * @return true if bit is 1
 * @return false if bit is 0
 */
template <typename T>
constexpr bool nth_bit(T num, int pos) { return (num >> pos) & 1;}

/**
 * @brief Null std::ostream implementation
 * 
 */
class nullstream_t : public std::ostream 
{
    class nullbuf_t : public std::streambuf 
    {
        public:
            int overflow( int c ) { return c; }
    } m_nb;

public:
    nullstream_t() : std::ostream( &m_nb ) {}
};

/**
 * @brief Global null std::ostream object
 * 
 */
extern nullstream_t nullstream;
