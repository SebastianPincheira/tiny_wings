#pragma once

#include "Config.hpp"
#include "utils/Utils.hpp"
#include "utils/Vec2.hpp"

class Game;

struct RenderSnap
{
    Vec2 m_playerPos;
    Vec2 m_viewCenter;
    Vec2 m_viewDimensions;

    RenderSnap(Vec2 playerPos, Vec2 viewCenter, Vec2 viewDimensions);

    RenderSnap operator+(const RenderSnap &rhs) const;
    RenderSnap operator*(float rhs) const;
};


class RenderState
{
private:
    Game &m_game;                              ///< The world the player inhabits.
    Vec2 m_viewCenter;                         ///< Center of the view.
    Vec2 m_prevViewCenter;                     ///< The previous value of the center (when floor was last generated).
    Vec2 m_viewDimensions;                     ///< Dimensions of the view. First coordinate is horizontal, second is vertical.
    std::array<std::uint8_t, 3> m_playerColor; ///< Color of the player.
    float m_playerRadius;                      ///< The radius of the player.
    Vec2 m_playerPos;                          ///< Possition of the player.
    std::vector<Vec2> m_floor;                 ///< triangle strip of the floor.
    float m_worldWidth;                        ///< Width of the world.

    float m_min_floor_height_smooth{0.f}; ///< Minimum height of the surface on screen (ADAM inspired exponential moving average).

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
    void updateMinFloor();

public:
    RenderState(Game &game, float worldWidth);

    void update();

    const Game &getGame() const;
    const Vec2 getViewCenter() const;
    const Vec2 getPrevViewCenter() const;
    const Vec2 getViewDimensions() const;
    const std::array<std::uint8_t, 3> getPlayerColor() const;
    const float getPlayerRadius() const;
    const Vec2 getPlayerPos() const;
    const float getWorldWidth() const;
    const std::vector<Vec2> &getFloor() const;
    const float getMinFloorHeight() const;
    const RenderSnap generateRenderSnap() const;
    void importRenderSnap(const RenderSnap &snap);
};

