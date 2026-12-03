#include "objects/World.hpp"

World::World(float width, float player_q_x, float player_q_y, float player_p_x, float player_p_y)
    : m_width{width}, m_player{player_q_x, player_q_y, player_p_x, player_p_y, *this}
{
}

float World::getTheoreticalHeight(float x) const
{
    return 4 * std::sin(x/4);
}

float World::getTheoreticalDerivative(float x) const
{
    // We use upwind difference scheme
    const float h{Config::epsilon};
    return (-3*getTheoreticalHeight(x) + 4*getTheoreticalHeight(x+h/2) - getTheoreticalHeight(x+h))/h;
}

float World::getHeight(float x) const
{
    // we use first order Taylor series to approximate the contact point. f(y) = a(y-x)+b.
    const float a{getTheoreticalDerivative(x)};
    const float r{m_player.getRadius()};
    // x-axis value where the circular player touches the first order approximation of the floor.
    const float x_o = x + r * a / std::sqrt(a * a + 1);
    // The sqrt term correspnds to how much higher the center should be than the surface.
    return getTheoreticalHeight(x_o) + std::sqrt(r * r - (x_o - x) * (x_o - x));
}

sf::Vector2f World::getTangent(float x)
{
    const float a{getTheoreticalDerivative(x)};
    const float r{m_player.getRadius()};
    // x-axis value where the circular player touches the first order approximation of the floor.
    const float x_o = x + r * a / std::sqrt(a * a + 1);
    const sf::Vector2f t{1, getTheoreticalDerivative(x_o)};
    return Utils::normalize(t);
}

const sf::Vector2f &World::gravity() const
{
    return m_gravity;
}

float World::getWidth() const
{
    return m_width;
}

void World::generateFloor(float x_i, float x_f, float dx)
{
    const float width{getWidth()};
    sf::VertexArray floor{sf::PrimitiveType::TriangleStrip};
    for (int n{0}; x_i + n * dx <= x_f; ++n)
    {
        const float x{x_i + n * dx};
        const float fx{getTheoreticalHeight(x)};
        const sf::Vertex top{{x, fx}};
        const sf::Vertex bot{{x, fx - width}};

        floor.append(top);
        floor.append(bot);
    }
    m_floor = floor;
}

const sf::VertexArray &World::getFloor() const
{
    return m_floor;
}

sf::VertexArray &World::getFloor()
{
    return m_floor;
}

const Player &World::getPlayer() const
{
    return m_player;
}

Player &World::getPlayer()
{
    return m_player;
}
