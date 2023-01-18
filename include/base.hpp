/**
 * @file base.hpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief Utility/helper functions for this project
 * @version 0.1
 * @date 2022-10-05
 *
 * @copyright Copyright (c) 2022
 *
 */
#pragma once

#include <concepts>
#include <cstdint>
#include <iostream>
#include <vector>
#include <regex>
#include <optional>
#include <sstream>

namespace fs = std::filesystem;

using Byte = unsigned char;

template <typename T>
class IteratorRange
{
private:
    T _start;
    T _end;
public:
    IteratorRange(const T& start_, const T& end_)
        : _start {start_}, _end {end_}
    {
    }

    inline T begin() const { return _start; }
    inline T end() const { return _end; }
};

template <typename T> 
inline IteratorRange<T> make_iterator_range(const T& start, const T& end = {}) {return IteratorRange<T>{start, end};}

/**
 * @brief Concept constraining type to numeric type (integral or floating point)
 *
 * @tparam T input type
 */
template <typename T>
concept Numeric = std::integral<T> or std::floating_point<T>;

/**
 * @brief Expands to size of n KB in bytes
 *
 * @param n num KB to get in bytes
 * @return constexpr size_t n KB in bytes
 */
constexpr size_t K(size_t n) { return n * 1024; }

/**
 * @brief Expands to size of n MB in bytes
 *
 * @param n num MB to get in bytes
 * @return constexpr size_t n MB in bytes
 */
constexpr size_t M(size_t n) { return n * 1024 * 1024; }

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
constexpr bool nth_bit(T num, int pos) { return (num >> pos) & 1; }

template <typename T>
constexpr T set_bit(const T num, int pos, bool bit) { return num ^ (-((uint8_t)bit) ^ num) & (1UL << pos); }

template <typename T>
constexpr void set_bit_mut(T& num, int pos, bool bit) { num ^= (-((uint8_t)bit) ^ num) & (1UL << pos); }


/**
 * @brief Split string into substrings using regex
 * @todo optomize?
 * 
 * @param str String to split
 * @param regex std::regex to match substrings
 * @param useRegexSep [default = false] Whether or not to use regex parameter as seperator between substrings.
 * @param maxsplit [optional] Maximum number of elements to produce. No limit if not provided.
 * @return std::vector\\<std::string> - vector containing split elements of str, fitting constraints of maxsplit
 */
inline std::vector<std::string> re_split(const std::string& str, const std::string& regex, bool useRegexSep = false,  std::optional<size_t> maxsplit = std::nullopt)
{
    auto r = std::regex {regex};
    std::sregex_token_iterator iter {str.begin(), str.end(), r, useRegexSep ? -1 : 0};
    std::sregex_token_iterator eos;

    size_t pos = 0;
    std::vector<std::string> split;
    std::stringstream back;
    back << "";
    for (auto& elem : make_iterator_range(iter, eos)) {
        if (!maxsplit || pos < *maxsplit) {
            if (!elem.str().empty()) {
                split.push_back(elem);
            }
        } else {
            back << elem.str() << ' ';
        }
        pos++;
    }
    if (!back.str().empty()) {
        split.push_back(back.str());
    }

    return split;
}

/**
 * @brief Replace regex match in string with fmt.
 * 
 * @param str String to replace matches in
 * @param regex Regex to use for matches
 * @param fmt Format string to replace matches with
 * @return std::string String with matched values replaced by fmt
 */
inline std::string re_replace(const std::string& str, const std::string& regex, const std::string& fmt)
{
    std::string out;
    std::regex r {regex};
    std::regex_replace(std::back_inserter(out), str.begin(), str.end(), r, fmt);
    return out;
}

/**
 * @brief Split string by regex seperator
 * 
 * @param str String to split
 * @param sep std::regex seperator
 * @param maxsplit [optional] Maximum number of elements to produce. No limit if not provided.
 * @return std::vector\\<std::string> - vector containing split elements of str, fitting constraints of maxsplit
 */
inline std::vector<std::string> re_split_by(const std::string& str, const std::string& sep, std::optional<size_t> maxsplit = std::nullopt)
{
    return re_split(str, sep, true, maxsplit);
}



/**
 * @brief Null std::ostream implementation
 *
 */
class nullstream_t : public std::ostream {
    class nullbuf_t : public std::streambuf {
    public:
        int overflow(int c) { return c; }
    } m_nb;

public:
    nullstream_t()
        : std::ostream(&m_nb)
    {
    }
};

/**
 * @brief Global null std::ostream object
 *
 */
extern nullstream_t nullstream;
