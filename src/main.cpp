/**
 * @file main.cpp
 */

#include "Puzzle.hpp"
#include "Graphics.hpp"
#include <iostream>
#include <stdexcept>

/**
 * @brief Entry point for the Day 01 container ID frequency solver.
 *
 * Reads a list of container IDs from a file specified via the command line
 * (defaulting to `"inputs/day01.txt"`), identifies the three most frequent
 * distinct IDs, and prints their frequencies and final product to standard output.
 *
 * Opens a raylib graphics window.
 *
 * @param argc Number of command-line arguments
 * @param argv Array of C-string arguments; `argv[1]`, if provided, specifies
 * the path to the input file
 * @return 0 on successful execution
 *
 * @pre The input file at `argv[1]` (or `"inputs/day01.txt"`) exists, is readable,
 * and contains at least three distinct valid 64-bit integer IDs.
 * @post Prints the total container count, the top three most frequent IDs with
 * their counts, and their computed product to `std::cout`
 * @post Launches the graphics window
 *
 * @throws std::runtime_error If the input file yeilds no IDs (`"Container absent"`),
 * fewer than three distinct IDs exist, or file I/O fails
 */
int main(int argc, char **argv)
{
    std::string path = "";
    if (argc > 1)
    {
        path = argv[1];
    }
    else
    {
        path = "inputs/day01.txt";
    }
    std::vector<std::int64_t> ids = advent::readIdsFromFile(path);
    if (ids.empty())
        throw std::runtime_error("Container absent");
    advent::Day01Result result = advent::solveDay01(ids);
    if (!result.hasThree)
        throw std::runtime_error("Needs to have at least three distinct IDs");
    std::cout << std::string(5, '=') << " Day 01 Result " << std::string(5, '=');
    std::cout << "\nContainers: " << ids.size() << "\n";
    std::cout << "Three most frequent ids and their counts:\n";
    for (int i = 0; i < 3; ++i)
    {
        std::cout << "  " << result.ranked[i].id << " - " << result.ranked[i].count << '\n';
    }
    std::cout << "Answer = " << result.product << '\n';

    advent::showDay01(result);

    return 0;
}