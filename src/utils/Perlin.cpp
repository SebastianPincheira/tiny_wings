#include "utils/Perlin.hpp"

Perlin::Perlin() = default;

Vec2 Perlin::randomValGrad() const
{
    constexpr std::array<float, 2> feasableGradients{-1.f, 1.f};
    float value{Random::uniform(-10, 10, m_mt)};
    float gradient{feasableGradients[Random::diceRoll(0, 1, m_mt)]};

    return Vec2{value, gradient};
}

void Perlin::updateLattice(unsigned int size)
{
    m_lattice.clear();
    for (std::size_t i{0}; i < size; ++i)
    {
        m_lattice.push_back(randomValGrad());
    }
}

float Perlin::operator()(float x) const
{
    if (x < m_firstLatticeValue || x > m_lattice.size() - 1)
    {
        throw std::invalid_argument("x is not in the interior of the convex hull of the lattice.");
    }
    int prev{std::floor((x - m_firstLatticeValue) / m_dilation)};
    int next{prev + 1};

    float prev_fx{
        linearMap(
            m_lattice[prev],
            (x - (m_firstLatticeValue + prev * m_dilation)))};
    float next_fx{
        linearMap(
            m_lattice[next],
            (x - (m_firstLatticeValue + next * m_dilation)))};

    return {
        (1 - interpol((x - m_firstLatticeValue) / m_dilation - prev)) * prev_fx + interpol((x - m_firstLatticeValue) / m_dilation - prev) * next_fx};
}
