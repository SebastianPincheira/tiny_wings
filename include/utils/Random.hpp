#pragma once

#include <chrono>
#include <random>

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
        return std::uniform_int_distribution<std::size_t>{min, max}(mt);
    }
    inline float uniform(float min, float max, std::mt19937 mt)
    {
        return std::uniform_real_distribution<float>{min, max}(mt);
    }
}
