/**
 * @file Puzzle.cpp
 * @brief Implements namespace advent defined in Puzzle.hpp
 */

#include "Puzzle.hpp"

#include <map>
#include <algorithm>
#include <limits>
#include <fstream>
#include <stdexcept>

namespace advent
{
    /**
     * @param stream input stream containing lines of ids
     * @returns vector of 64-bit ids parsed from input stream
     *
     * @throws runtime error if unable to convert a line to 64-bit integer
     * @throws runtime error if line is not fully parsed
     * @throws runtime error if @c stream.bad() is true
     */
    std::vector<std::int64_t> readIds(std::istream &stream)
    {
        std::vector<std::int64_t> ids;
        std::string token;
        while (stream >> token)
        {
            std::size_t used = 0;
            std::int64_t id = 0;
            try
            {
                id = std::stoll(token, &used, 10);
            }
            catch (const std::exception &)
            {
                throw std::runtime_error("Invalid container ID: " + token);
            }
            if (used != token.size())
                throw std::runtime_error("Invalid container ID: " + token);
            ids.push_back(id);
        }
        if (stream.bad())
            throw std::runtime_error("Error reading puzzle input");
        return ids;
    }

    /**
     * @param path input file name
     * @returns a vector of 64-bit ids parsed from file in @c path
     * @throws runtime error if file stream contains error
     *
     * @note See @c `readIds(std::istream&)` for token parsing rules and stream error conditions
     */
    std::vector<std::int64_t> readIdsFromFile(const std::string &path)
    {
        std::ifstream in(path);
        if (!in)
            throw std::runtime_error("Cannot open input file: " + path);
        return readIds(in);
    }

    /**
     * @brief Sorts ids by frequency descending, and multiplies the three most common ids
     *
     * Uses id ascending as tie breaker
     *
     * @param ids  retrieved ids from given file
     *
     * @returns Day01Result with ranked ids and product of the three most frequent ids
     *
     * @pre @c ids cannot be empty
     *
     * @post if result.hasThree = false, then there are less than 3 distinct IDs
     *
     * @throws runtime error if the candidate id is negative
     *
     * @throws overflow error if product exceeds signed 64-bit range
     */
    Day01Result solveDay01(const std::vector<std::int64_t> &ids)
    {
        std::map<std::int64_t, std::size_t> id_count;
        for (const std::int64_t &id : ids)
            id_count[id]++;
        Day01Result result;
        for (const auto &[id, count] : id_count)
        {
            result.ranked.push_back({id, count});
        }
        std::sort(result.ranked.begin(), result.ranked.end(),
                  [](const Frequency &a, const Frequency &b)
                  {
                      if (a.count != b.count)
                          return a.count > b.count;
                      return a.id < b.id;
                  });
        if (result.ranked.size() < 3)
            return result;
        result.hasThree = true;
        std::int64_t product = 1;
        for (std::size_t i = 0; i < 3; ++i)
        {
            const std::int64_t id = result.ranked[i].id;
            if (id < 0)
                throw std::runtime_error("Negative ID is unsupported for the product");
            if (id != 0 && product > std::numeric_limits<std::int64_t>::max() / id)
                throw std::overflow_error("Product exceeds signed 64-bit range");
            product *= id;
        }
        result.product = product;
        return result;
    }
}