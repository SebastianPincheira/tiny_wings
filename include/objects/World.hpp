#pragma once

#include <SFML/Graphics.hpp>
#include "logic/Utils.hpp"
#include "Config.hpp"
#include "objects/Player.hpp"
#include <iostream>
#include <cmath>

struct World
{
private:
    sf::Vector2f m_gravity{0, -Config::GRAVITY}; ///< Gravity of the world.
    Player m_player;                             ///< The player in the world.

public:
    /**
     * @brief Initializes a world.
     *
     * @param q_x Player's x-axis initial position.
     * @param q_y Player's y-axis initial position.
     * @param p_x Player's x-axis initial velocity.
     * @param p_x Player's y-axis initial velocity.
     */
    World(float player_q_x, float player_q_y, float player_p_x, float player_p_y);

    /**
     * @brief Returns f(x) for a given x, where f is such that the floor is the graph of f.
     *
     * @param x Position in the x-axis.
     */
    float getTheoreticalHeight(float x) const;

    /**
     * @brief Returns the derivative of the theoretical height at x
     *
     * @param x Position in the x-axis.
     */
    float getTheoreticalDerivative(float x) const;

    /**
     * @brief Returns the center of a player laying over the graph of f at (x,f(x)).
     *
     * @param x Position in the x-axis.
     */
    float getHeight(float x) const;

    /**
     * @brief Returns the unit tangent vector to the floor given by d/dt|_x (t,f(t)).
     *
     * @param x x-axis value at which the tangent is calculated.
     */
    sf::Vector2f getTangent(float x);

    /**
     * @brief Returns constant reference to the gravity of the world.
     */
    const sf::Vector2f& gravity() const;

    /**
     * @brief Returns a constant reference to the player in the world.
     */
    const Player &getPlayer() const;

    /**
     * @brief Returns a reference to the player in the world.
     */
    Player &getPlayer();
};
