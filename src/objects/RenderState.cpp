#include "logic/Game.hpp"
#include "objects/RenderState.hpp"

constexpr sf::Vector2f ratio{Config::WINDOW_WIDTH, -Config::WINDOW_HEIGHT};

RenderState::RenderState(Game &game)
    : m_game{game},
      m_min_floor_height{m_game.getWorld().getHeight(m_game.getWorld().getPlayer().q().x)},
      m_playerRadius{m_game.getWorld().getPlayer().getRadius()}

{
    std::array<float, 2> playerPos{m_game.getWorld().getPlayer().q().x, m_game.getWorld().getPlayer().q().y};
    const float viewCenter_x{playerPos[0] + m_viewDimensions[0] / 3.f};
    const float viewCenter_y{(m_min_floor_height + playerPos[1]) / 2.f};

    m_prevViewCenter = std::array<float, 2>{viewCenter_x, viewCenter_y};
}

void RenderState::updateViewDimensions()
{
    std::array<float, 2> playerPos{m_game.getWorld().getPlayer().q().x, m_game.getWorld().getPlayer().q().y};
    const float height{-(Utils::abs(m_min_floor_height - playerPos[1]) + Config::MIN_SCREEN_HEIGHT)};
    const float width{height * ratio.x / ratio.y};

    m_viewDimensions = std::array<float, 2>{width, height};
}

void RenderState::updateViewCenter()
{
    std::array<float, 2> playerPos{m_game.getWorld().getPlayer().q().x, m_game.getWorld().getPlayer().q().y};
    const float viewCenter_x{playerPos[0] + m_viewDimensions[0] / 3.f};
    const float viewCenter_y{(m_min_floor_height + playerPos[1]) / 2.f};

    m_viewCenter = std::array<float, 2>{viewCenter_x, viewCenter_y};
}

void RenderState::updatePlayerColor()
{
    if (m_game.getWorld().getPlayer().getFalling())
        m_playerColor = std::array<std::uint8_t, 3>{245, 66, 66};
    else
        m_playerColor = std::array<std::uint8_t, 3>{66, 66, 245};
}

void RenderState::update()
{
    m_playerPos = std::array<float, 2>{m_game.getWorld().getPlayer().q().x, m_game.getWorld().getPlayer().q().y};
    updateViewDimensions();
    updateViewCenter();
    updatePlayerColor();
    updateFloor();
}

const Game &RenderState::getGame() const
{
    return m_game;
}

const std::array<float, 2> RenderState::getViewCenter() const
{
    return m_viewCenter;
}

const std::array<float, 2> RenderState::getPrevViewCenter() const
{
    return m_prevViewCenter;
}

const std::array<float, 2> RenderState::getViewDimensions() const
{
    return m_viewDimensions;
}

const std::array<std::uint8_t, 3> RenderState::getPlayerColor() const
{
    return m_playerColor;
}

const float RenderState::getPlayerRadius() const
{
    return m_playerRadius;
}

const std::array<float, 2> RenderState::getPlayerPos() const
{
    return m_playerPos;
}

const float RenderState::getWorldWidth() const
{
    return m_worldWidth;
}

const std::vector<std::array<float, 2>> &RenderState::getFloor() const
{
    return m_floor;
}

void RenderState::updateFloor()
{
    const float left_margin{m_viewCenter[0] - 0.5f * m_viewDimensions[0]};
    const float right_margin{m_viewCenter[0] + 0.5f * m_viewDimensions[0]};
    if (
        m_floor.size() == 0 ||
        Utils::abs(m_viewCenter[0] - m_prevViewCenter[0]) >= 0.5 * m_viewDimensions[0])
    {
        const float dx{0.1};
        const float x_i{left_margin - m_viewDimensions[0]};
        const float x_f{left_margin + 4.f * m_viewDimensions[0]};
        std::vector<std::array<float, 2>> floor{};
        for (int n{0}; x_i + n * dx <= x_f; ++n)
        {
            const float x{x_i + n * dx};
            const float fx{m_game.getWorld().getTheoreticalHeight(x)};
            const std::array<float, 2> top{{x, fx}};
            const std::array<float, 2> bot{{x, fx - m_worldWidth}};

            floor.push_back(top);
            floor.push_back(bot);
        }
        m_floor = floor;
        m_prevViewCenter = m_viewCenter;
    }

    float dx{m_viewDimensions[0] / 1000.f};
    for (std::size_t n{0}; left_margin + dx * n <= right_margin; ++n)
    {
        m_min_floor_height = Utils::min(
            m_min_floor_height, m_game.getWorld().getHeight(left_margin + dx * n));
    }
}
