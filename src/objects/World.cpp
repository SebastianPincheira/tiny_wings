#include "objects/World.hpp"
#include "logic/Game.hpp"

World::World(float player_q_x, float player_q_y, float player_p_x, float player_p_y, Game &game)
    : m_player{player_q_x, player_q_y, player_p_x, player_p_y, *this}, m_game{game}
{
}

float World::getTheoreticalHeight(float x) const
{
    Floors::FloorFunction floor{Floors::floorFunctions[Config::FLOOR_LOGIC]};
    return floor(x, m_game.getSeed());
}

float World::getTheoreticalDerivative(float x) const
{
    // We use upwind difference scheme
    const float h{Config::epsilon};
    return (-3 * getTheoreticalHeight(x) + 4 * getTheoreticalHeight(x + h / 2) - getTheoreticalHeight(x + h)) / h;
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

Vec2 World::getTangent(float x)
{
    const float a{getTheoreticalDerivative(x)};
    const float r{m_player.getRadius()};
    // x-axis value where the circular player touches the first order approximation of the floor.
    const float x_o = x + r * a / std::sqrt(a * a + 1);
    const Vec2 t{1, getTheoreticalDerivative(x_o)};
    return t.normalized();
}

const Vec2 &World::gravity() const
{
    return m_gravity;
}

const Player &World::getPlayer() const
{
    return m_player;
}

Player &World::getPlayer()
{
    return m_player;
}
