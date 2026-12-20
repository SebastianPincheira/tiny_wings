#pragma once

#include <stdexcept>
#include <array>
#include "utils/Random.hpp"
#include "utils/Utils.hpp"
#include "utils/Vec2.hpp"

class Perlin
{
private:
    std::mt19937 m_mt{Random::generate()}; ///< Random number generator.
    std::vector<Vec2> m_lattice{};         ///< Enumeration of pais [value, gradient] at lattice points.
    float m_firstLatticeValue;             ///< The possition corresponding the the first entry of the lattice.
    float m_dilation{1.f};                 ///< Noisy factor.

    /**
     * @brief Provide a random value and gradietn for a lattice point.
     */
    Vec2 randomValGrad() const;

    inline float interpol(float x) const
    {
        return 6 * Utils::power(x, 5u) - 15 * Utils::power(x, 4u) + 10 * Utils::power(x, 3u);
    }
    inline float linearMap(const Vec2 &valGrad, float x) const
    {
        return valGrad.x + valGrad.y * x;
    }

public:
    /**
     * @brief Initializes a Perlin object.
     */
    Perlin();

    /**
     * @brief Updates the values and gradients at the lattice.
     *
     * @param size ammount of lattice points.
     */
    void updateLattice(unsigned int size);

    /**
     * @brief Evaluates the Perlin noise.
     *
     * @param x Value at which we want to evaluate.
     */
    float operator()(float x) const;
};
