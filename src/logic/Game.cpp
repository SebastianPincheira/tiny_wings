#include "logic/Game.hpp"

constexpr float logic_period{1.f / Config::LOGIC_HZ};
constexpr float render_period{1.f / Config::RENDER_HZ};

Game::Game(float q_x, float q_y, float p_x, float p_y, bool headless, float width, std::uint64_t seed)
    : m_world{q_x, q_y, p_x, p_y, *this}, m_headless{headless}, m_renderState{*this, width}, m_seed{seed}
{
}

void Game::run()
{
    if (m_headless)
    {
        while (true)
            update(logic_period);
        return;
    }

    std::optional<sf::RenderWindow> window;
    std::optional<double> render_accumulator{0.0};
    if (not m_headless)
    {
        window.emplace(
            sf::VideoMode(
                {static_cast<unsigned int>(Config::WINDOW_WIDTH),
                 static_cast<unsigned int>(Config::WINDOW_HEIGHT)}),
            "Tiny Wings");
        // window->setVerticalSyncEnabled(true);
    }

    double logic_accumulator{0.0};
    TimeStamp currentTime{Clock::now()};
    m_renderState.update();
    RenderSnap previousState{m_renderState.generateRenderSnap()};
    RenderSnap currentState{m_renderState.generateRenderSnap()};
    while (not window || window->isOpen())
    {
        if (window)
            processEvents(*window);

        const TimeStamp newTime{Clock::now()};
        double frameTime{std::chrono::duration<double>(newTime - currentTime).count()};
        if (frameTime > 0.25)
            frameTime = 0.25;
        currentTime = newTime;

        logic_accumulator += frameTime;
        while (logic_accumulator >= logic_period)
        {
            if (logic_accumulator < 2 * logic_period)
            {
                m_renderState.update();
                previousState = m_renderState.generateRenderSnap();
            }

            update(logic_period);

            if (logic_accumulator < 2 * logic_period)
            {
                m_renderState.update();
                currentState = m_renderState.generateRenderSnap();
            }

            logic_accumulator -= logic_period;
        }

        *render_accumulator += frameTime;
        if (window && render_accumulator >= render_period)
        {
            double alpha = logic_accumulator / logic_period;
            const RenderSnap snapToRender{previousState * (1 - alpha) + currentState * alpha};
            m_renderState.importRenderSnap(snapToRender);
            render(*window);
            *render_accumulator -= render_period;
        }
    }
}
