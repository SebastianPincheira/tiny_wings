#include "logic/Game.hpp"

void Game::render(sf::RenderWindow &window)
{
    const Player &player{m_world.getPlayer()};
    const float radius{player.getRadius()};
    sf::VertexArray &floor{m_world.getFloor()};
    constexpr sf::Vector2f ratio{Config::WINDOW_WIDTH, -Config::WINDOW_HEIGHT};
    const float height{-(Utils::abs(m_world.getHeight(player.q().x) - player.q().y) + Config::MIN_SCREEN_HEIGHT)};
    const float width{height * ratio.x / ratio.y};

    /*
    sf::View view{
        {player.q().x + width / 3.f,
            (m_world.getHeight(player.q().x) + player.q().y) / 2.f},
        sf::Vector2f{width, height}};
    window.setView(view);
    */

    window.clear(sf::Color::Black);

    // View prepare
    // const float height{Utils::abs(m_world.getHeight(player.q().x) - player.q().y + 4.f / Config::epsilon) * 1.1f};
    // const float width{height * ratio.x / ratio.y};
    sf::View view(
        {player.q().x + width / 3.f, (m_world.getHeight(player.q().x) + player.q().y) / 2.f},
        sf::Vector2f{width, height});
    window.setView(view);

    // PLayer prepare
    sf::CircleShape shape(radius);
    shape.setOrigin({radius, radius});
    shape.setFillColor(sf::Color(100, 250, 50));
    shape.setPosition(player.q());

    // world prepare
    /**
     * We render the world via chunks of width equal the width of the view.
     * We render 3 chunks at a time: a central chunk where the player is, one behind and one in front.
     * The render gets updated only when the player leaves the central chunk.
     */
    float previous_center_of_chunk{floor.getBounds().getCenter().x};
    if (
        floor.getVertexCount() == 0 or
        Utils::abs(view.getCenter().x - previous_center_of_chunk) >= 0.5f * width)
    {
        float dx{0.1};
        float left_margin{view.getCenter().x - width / 2.f};
        float x_i{left_margin - width};
        float x_f{left_margin + 4.f * width};
        m_world.generateFloor(x_i, x_f, dx);
    }

    // Draw
    window.draw(shape);
    window.draw(floor);

    window.display();
}
