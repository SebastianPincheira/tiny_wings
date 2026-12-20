#include "logic/Game.hpp"

const sf::Vector2f Vec2toVector2f(const Vec2 &vec)
{
    return {vec.x, vec.y};
}

void Game::render(sf::RenderWindow &window)
{
    const sf::Vector2f centerView{Vec2toVector2f(m_renderState.getViewCenter())};
    const sf::Vector2f viewDimensions{Vec2toVector2f(m_renderState.getViewDimensions())};
    const float playerRadius{
        m_renderState.getPlayerRadius()};
    const sf::Color playerColor{
        m_renderState.getPlayerColor()[0],
        m_renderState.getPlayerColor()[1],
        m_renderState.getPlayerColor()[2]};
    const sf::Vector2f playerPos{Vec2toVector2f(m_renderState.getPlayerPos())};

    window.clear(sf::Color::Black);

    // View prepare
    sf::View view(centerView, viewDimensions);
    window.setView(view);

    // PLayer prepare
    sf::CircleShape shape(playerRadius);
    shape.setOrigin({playerRadius, playerRadius});
    shape.setFillColor(playerColor);
    shape.setPosition(playerPos);

    // Floor prepare
    sf::VertexArray floor{sf::PrimitiveType::TriangleStrip};
    for (std::size_t n{0}; n < m_renderState.getFloor().size(); ++n)
    {
        floor.append(
            sf::Vertex{
                sf::Vector2f{
                    m_renderState.getFloor()[n].x,
                    m_renderState.getFloor()[n].y}});
    }

    // Draw
    window.draw(shape);
    window.draw(floor);

    window.display();
}
