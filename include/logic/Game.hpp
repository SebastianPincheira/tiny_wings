#pragma once

#include <chrono>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include "objects/World.hpp"
#include "objects/RenderState.hpp"
#include "utils/Vec2.hpp"
#include "Config.hpp"
#include "utils/Random.hpp"
#include <cstdint>
#include <chrono>

using Clock = std::chrono::steady_clock;
using TimeStamp = std::chrono::steady_clock::time_point;

class Game
{
private:
    World m_world;
    RenderState m_renderState;
    bool m_headless{};
    std::uint64_t m_seed;

public:
    Game(float q_x, float q_y, float p_x, float p_y, bool headless, float width_of_world, std::uint64_t seed = Random::generateSeed());
    void run();
    void processEvents(sf::Window &window) const;
    void update(float dt);
    void render(sf::RenderWindow &window);

    const World &getWorld() const
    {
        return m_world;
    }

    const uint64_t getSeed() const
    {
        return m_seed;
    }
};
