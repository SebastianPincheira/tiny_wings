#include "objects/World.hpp"

namespace PrivateFloors
{
    float trigonometric(float x, uint64_t seed)
    {
        return 8.f * std::sin(x / 8.f) - x / 10.f;
    }

    namespace PerlinHelpers
    {
        Vec2 hash64(uint64_t x, uint64_t seed)
        {
            x += seed;
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
            x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
            x = x ^ (x >> 31);

            float value = Config::HILL_HEIGHTS * static_cast<float>(x >> 40) * (2.f / 16777216.f) - 1.f;
            float gradient = Config::LATTICE_GRADIENTS * ((x & 1ULL) ? 1.f : -1.f);

            return {value, gradient};
        }

        float linearMap(const Vec2 &valGrad, float x)
        {
            return valGrad.x + valGrad.y * x;
        }

        float interpol(float x)
        {
            return 6 * Utils::power(x, 5u) - 15 * Utils::power(x, 4u) + 10 * Utils::power(x, 3u);
        }
    } // namespace PerlinHelpers

    float perlin(float x, uint64_t seed)
    {
        float dilation{Config::LATTICE_SEPARATION};
        float prev_f{dilation * std::floor(x / dilation)};
        float next_f{prev_f + dilation};
        uint64_t prev{};
        if (prev_f >= 0)
        {
            prev = static_cast<uint64_t>(prev_f / dilation);
        }
        else
        {
            prev = static_cast<uint64_t>(2.f * Utils::abs(prev_f) / dilation);
        }
        uint64_t next = prev + 1;
        Vec2 prev_valGrad{PerlinHelpers::hash64(prev, seed)};
        Vec2 next_valGrad{PerlinHelpers::hash64(next, seed)};

        float prev_fx{PerlinHelpers::linearMap(
            prev_valGrad,
            (x - prev_f))};
        float next_fx{PerlinHelpers::linearMap(
            next_valGrad,
            (x - next_f))};

        return {
            (1 - PerlinHelpers::interpol((x - prev_f) / dilation)) * prev_fx + PerlinHelpers::interpol((x - prev_f) / dilation) * next_fx};
    }
}

namespace Floors
{
    using FloorFunction = std::function<float(float, uint64_t)>;
    std::unordered_map<std::string, FloorFunction> floorFunctions{
        {"trigonometric", PrivateFloors::trigonometric},
        {"perlin", PrivateFloors::perlin}};
}
