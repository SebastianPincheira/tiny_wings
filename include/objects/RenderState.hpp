#pragma once

#include "Config.hpp"
#include "logic/Utils.hpp"

class Game;

class RenderState
{
private:
    Game &m_game;                              ///< The world the player inhabits.
    std::array<float, 2> m_viewCenter;         ///< Center of the view.
    std::array<float, 2> m_prevViewCenter;     ///< The previous value of the center (when floor was las generated).
    std::array<float, 2> m_viewDimensions;     ///< Dimensions of the view. First coordinate is horizontal, second is vertical.
    std::array<std::uint8_t, 3> m_playerColor; ///< Color of the player.
    float m_playerRadius;                      ///< The radius of the player.
    std::array<float, 2> m_playerPos;          ///< Possition of the player.
    std::vector<std::array<float, 2>> m_floor; ///< triangle strip of the floor.
    float m_worldWidth{Config::WORLD_WIDTH};   ///< Width of the world.

    float m_min_floor_height; ///< Minimum height of the surface on screen.

    void updateViewCenter();
    void updateViewDimensions();
    void updatePlayerColor();
    /**
     * @brief
     * The floor consists of the set U_i {x_i,f(x_i)}. This function returns x_n, f(x_n).
     * We render the world via chunks of width equal the width of the view.
     * We render 3 chunks at a time: a central chunk where the player is, one behind and one in front.
     * The render gets updated only when the player leaves the central chunk.
     */
    void updateFloor();
    void updateMinimumValue();

public:
    RenderState(Game &game);

    void update();

    const Game &getGame() const;
    const std::array<float, 2> getViewCenter() const;
    const std::array<float, 2> getPrevViewCenter() const;
    const std::array<float, 2> getViewDimensions() const;
    const std::array<std::uint8_t, 3> getPlayerColor() const;
    const float getPlayerRadius() const;
    const std::array<float, 2> getPlayerPos() const;
    const float getWorldWidth() const;
    const std::vector<std::array<float, 2>> &getFloor() const;
};
