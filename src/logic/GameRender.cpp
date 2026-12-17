#include "logic/Game.hpp"

void Game::render(sf::RenderWindow &window)
{
    const sf::Vector2f centerView{
        m_renderState.getViewCenter().x,
        m_renderState.getViewCenter().y};
    const sf::Vector2f viewDimensions{
        m_renderState.getViewDimensions().x,
        m_renderState.getViewDimensions().y};
    const float playerRadius{
        m_renderState.getPlayerRadius()};
    const sf::Color playerColor{
        m_renderState.getPlayerColor()[0],
        m_renderState.getPlayerColor()[1],
        m_renderState.getPlayerColor()[2]};
    const sf::Vector2f playerPos{
        m_renderState.getPlayerPos().x,
        m_renderState.getPlayerPos().y,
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
                    m_renderState.getFloor()[n].x,
                    m_renderState.getFloor()[n].y}});
    }

    const float minFloorHeight{m_renderState.getMinFloorHeight()};

    sf::VertexArray minFloorLine{sf::PrimitiveType::Lines};
    minFloorLine.append(sf::Vertex{
        sf::Vector2f{-100000.f, minFloorHeight},
        sf::Color::Red});
    minFloorLine.append(sf::Vertex{
        sf::Vector2f{100000.f, minFloorHeight},
        sf::Color::Red});

    // Draw
    window.draw(shape);
    window.draw(floor);
    window.draw(minFloorLine);

    window.display();
}
