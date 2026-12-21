#pragma once

#include <chrono>
#include <random>
#include <cstdint>

namespace Random
{
    inline std::mt19937 generate()
    {
        std::random_device rd{};

        std::seed_seq ss{
            static_cast<std::seed_seq::result_type>(std::chrono::steady_clock::now().time_since_epoch().count()),
            rd(), rd(), rd(), rd(), rd(), rd(), rd()};

        return std::mt19937{ss};
    }

    inline int diceRoll(int min, int max, std::mt19937 mt)
    {
        return std::uniform_int_distribution<std::size_t>{static_cast<unsigned long long>(min), static_cast<unsigned long long>(max)}(mt);
    }
    inline float uniform(float min, float max, std::mt19937 mt)
    {
        return std::uniform_real_distribution<float>{min, max}(mt);
    }
    inline std::uint64_t generateSeed()
    {
        std::mt19937 engine = generate();

        return (static_cast<std::uint64_t>(engine()) << 32) | engine();
    }
}
