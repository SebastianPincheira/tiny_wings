#include "logic/Game.hpp"

void Game::render(sf::RenderWindow &window)
{
    const sf::Vector2f centerView{
        m_renderState.getViewCenter()[0],
        m_renderState.getViewCenter()[1]};
    const sf::Vector2f viewDimensions{
        m_renderState.getViewDimensions()[0],
        m_renderState.getViewDimensions()[1]};
    const float playerRadius{
        m_renderState.getPlayerRadius()};
    const sf::Color playerColor{
        m_renderState.getPlayerColor()[0],
        m_renderState.getPlayerColor()[1],
        m_renderState.getPlayerColor()[2]};
    const sf::Vector2f playerPos{
        m_renderState.getPlayerPos()[0],
        m_renderState.getPlayerPos()[1],
    };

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
                    m_renderState.getFloor()[n][0],
                    m_renderState.getFloor()[n][1]}});
    }

    // Draw
    window.draw(shape);
    window.draw(floor);

    window.display();
}
