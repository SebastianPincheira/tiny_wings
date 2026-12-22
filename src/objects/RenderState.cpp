#include "logic/Game.hpp"
#include "objects/RenderState.hpp"

constexpr sf::Vector2f ratio{Config::WINDOW_WIDTH, -Config::WINDOW_HEIGHT};

RenderState::RenderState(Game &game, float worldWidth)
    : m_game{game},
      m_worldWidth{worldWidth},
      m_playerRadius{m_game.getWorld().getPlayer().getRadius()}

{
    Vec2 playerPos{m_game.getWorld().getPlayer().q().x, m_game.getWorld().getPlayer().q().y};

    const float height{-(Utils::abs(m_game.getWorld().getHeight(playerPos.x) - playerPos.y) + Config::MIN_SCREEN_HEIGHT)};
    const float width{height * ratio.x / ratio.y};

    m_viewDimensions = Vec2{width, height};

    const float viewCenter_x{playerPos.x + m_viewDimensions.x / 3.f};
    const float viewCenter_y{(m_min_floor_height_smooth + playerPos.y) / 2.f};

    m_viewCenter = Vec2{viewCenter_x, viewCenter_y};
    m_prevViewCenter = m_viewCenter;
}

void RenderState::updateViewDimensions()
{
    Vec2 playerPos{m_game.getWorld().getPlayer().q().x, m_game.getWorld().getPlayer().q().y};
    const float height{-(Utils::abs(m_min_floor_height_smooth - playerPos.y) + Config::MIN_SCREEN_HEIGHT)};
    const float width{height * ratio.x / ratio.y};

    m_viewDimensions = {
        Config::MOVING_WINDOW_WEIGHT * m_viewDimensions + (1 - Config::MOVING_WINDOW_WEIGHT) * Vec2{width, height}};
}

void RenderState::updateViewCenter()
{
    Vec2 playerPos{m_game.getWorld().getPlayer().q().x, m_game.getWorld().getPlayer().q().y};
    const float viewCenter_x{playerPos.x + m_viewDimensions.x / 3.f};
    const float viewCenter_y{(m_min_floor_height_smooth + playerPos.y) / 2.f};

    m_viewCenter = {
        Config::MOVING_WINDOW_WEIGHT * m_viewCenter + (1 - Config::MOVING_WINDOW_WEIGHT) * Vec2{viewCenter_x, viewCenter_y}};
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
    m_playerPos = Vec2{m_game.getWorld().getPlayer().q().x, m_game.getWorld().getPlayer().q().y};
    updateMinFloor();
    updateViewDimensions();
    updateViewCenter();
    updatePlayerColor();
    updateFloor();
}

const Game &RenderState::getGame() const
{
    return m_game;
}

const Vec2 RenderState::getViewCenter() const
{
    return m_viewCenter;
}

const Vec2 RenderState::getPrevViewCenter() const
{
    return m_prevViewCenter;
}

const Vec2 RenderState::getViewDimensions() const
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

const Vec2 RenderState::getPlayerPos() const
{
    return m_playerPos;
}

const float RenderState::getWorldWidth() const
{
    return m_worldWidth;
}

const std::vector<Vec2> &RenderState::getFloor() const
{
    return m_floor;
}

void RenderState::updateFloor()
{
    const float left_margin{m_viewCenter.x - 0.5f * m_viewDimensions.x};
    const float right_margin{m_viewCenter.x + 0.5f * m_viewDimensions.x};
    if (
        m_floor.size() == 0 ||
        Utils::abs(m_viewCenter.x - m_prevViewCenter.x) >= 0.5 * m_viewDimensions.x)
    {
        const float dx{0.1};
        const float x_i{left_margin - m_viewDimensions.x};
        const float x_f{left_margin + 4.f * m_viewDimensions.x};
        std::vector<Vec2> floor{};
        for (int n{0}; x_i + n * dx <= x_f; ++n)
        {
            const float x{x_i + n * dx};
            const float fx{m_game.getWorld().getTheoreticalHeight(x)};
            const Vec2 top{x, fx};
            const Vec2 bot{x, fx - m_worldWidth};

            floor.push_back(top);
            floor.push_back(bot);
        }
        m_floor = floor;
        m_prevViewCenter = m_viewCenter;
    }
}

void RenderState::updateMinFloor()
{
    const float left_margin{m_viewCenter.x - 0.5f * m_viewDimensions.x};
    const float right_margin{m_viewCenter.x + 0.5f * m_viewDimensions.x};
    float dx{10.f};
    float min_floor_height{m_game.getWorld().getTheoreticalHeight(m_playerPos.x)};
    for (int n{0}; left_margin + dx * n <= right_margin; ++n)
    {
        min_floor_height = Utils::min(
            min_floor_height, m_game.getWorld().getTheoreticalHeight(left_margin + dx * n));
    }
    float smoot_parameter{0.99};
    m_min_floor_height_smooth = {
        smoot_parameter * m_min_floor_height_smooth + (1 - smoot_parameter) * min_floor_height};
}

const float RenderState::getMinFloorHeight() const
{
    return m_min_floor_height_smooth;
}

const RenderSnap RenderState::generateRenderSnap() const
{
    return RenderSnap(m_playerPos, m_viewCenter, m_viewDimensions);
}

void RenderState::importRenderSnap(const RenderSnap &snap)
{
    m_playerPos = snap.m_playerPos;
    m_viewCenter = snap.m_viewCenter;
    m_viewDimensions = snap.m_viewDimensions;
}

RenderSnap::RenderSnap(Vec2 playerPos, Vec2 viewCenter, Vec2 viewDimensions)
    : m_playerPos{playerPos}, m_viewCenter{viewCenter}, m_viewDimensions{viewDimensions}
{
}

RenderSnap RenderSnap::operator+(const RenderSnap &rhs) const
{
    Vec2 playerPos{this->m_playerPos + rhs.m_playerPos};
    Vec2 viewCenter{this->m_viewCenter + rhs.m_viewCenter};
    Vec2 viewDimensions{this->m_viewDimensions + rhs.m_viewDimensions};
    return RenderSnap(playerPos, viewCenter, viewDimensions);
}

RenderSnap RenderSnap::operator*(float rhs) const
{
    Vec2 playerPos{this->m_playerPos * rhs};
    Vec2 viewCenter{this->m_viewCenter * rhs};
    Vec2 viewDimensions{this->m_viewDimensions * rhs};
    return RenderSnap(playerPos, viewCenter, viewDimensions);
}
