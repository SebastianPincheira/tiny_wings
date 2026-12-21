#include "logic/Game.hpp"

constexpr sf::Time logic_period{sf::seconds(1.f / Config::LOGIC_HZ)};
constexpr sf::Time render_period{sf::seconds(1.f / Config::RENDER_HZ)};

Game::Game(float q_x, float q_y, float p_x, float p_y, bool headless, float width, std::uint64_t seed)
    : m_world{q_x, q_y, p_x, p_y, *this}, m_headless{headless}, m_renderState{*this, width}, m_seed{seed}
{
}

void Game::run()
{
    std::optional<sf::RenderWindow> window;
    std::optional<sf::Clock> render_clock;
    if (not m_headless)
    {
        window.emplace(
            sf::VideoMode(
                {static_cast<unsigned int>(Config::WINDOW_WIDTH),
                 static_cast<unsigned int>(Config::WINDOW_HEIGHT)}),
            "Tiny Wings");
        window->setVerticalSyncEnabled(true);
        render_clock.emplace();
    }

    sf::Clock logic_clock;
    while (not window || window->isOpen())
    {
        if (window)
            processEvents(*window);

        if (logic_clock.getElapsedTime() >= logic_period)
        {
            const sf::Time dt = logic_clock.restart();
            update(dt.asSeconds());
        }

        if (window && render_clock->getElapsedTime() >= render_period)
            m_renderState.update();
        render(*window);
    }
}
