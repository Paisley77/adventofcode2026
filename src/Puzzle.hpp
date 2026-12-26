/**
 * @file Puzzle.hpp
 * @brief Defines the advent namespace
 *
 * Provides data structures, file input parsing, and main solvers.
 *
 */

#pragma once

#include <cstdint>
#include <vector>
#include <string>
#include <istream>

namespace advent
{
    struct Frequency
    {
        std::int64_t id;
        std::size_t count = 0;
    };

    struct Day01Result
    {
        std::vector<Frequency> ranked;
        std::int64_t product = 0;
        bool hasThree = false;
    };

    std::vector<std::int64_t> readIds(std::istream &stream);
    std::vector<std::int64_t> readIdsFromFile(const std::string &path);
    Day01Result solveDay01(const std::vector<std::int64_t> &ids);
}