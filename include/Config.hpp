#pragma once
#include <numbers>
#include <string>
#include <array>
#include <string_view>

namespace Config
{
    // Rednering logic
    constexpr float WINDOW_WIDTH{1920.f};  ///< The width of the window openned for the game.
    constexpr float WINDOW_HEIGHT{1080.f}; ///< The height of the window openned for the game.
    constexpr float LOGIC_HZ{120.f};       ///< Frequency at which the game logic runs.
    constexpr float RENDER_HZ{60.f};       ///< Frequency of the rendering (fps).
    constexpr bool HEADLESS{false};        ///< Weather to run the game headless mode
    constexpr std::string FLOOR_LOGIC{     ///< How the floor is generated.
                                      std::array<std::string_view, 2>{
                                          "trigonometric",
                                          "perlin"}[1]};
    constexpr float LATTICE_SEPARATION{50.f}; ///< How far are point from eachother in the llatice for Perlin noise.
    constexpr float LATTICE_GRADIENTS{0.5f};  ///< Lattice points gradients get sammpled in LG * {-1,1}.
    constexpr float HILL_HEIGHTS{20.f};       ///< Lattice points valued get sampled uniformely in HH * [-1,1).

    // Visuals
    constexpr float PLAYER_RADIUS{2.0f};         ///< The radius of the (circular) player.
    constexpr float WORLD_WIDTH{200.f};          ///< Width of the world
    constexpr float MIN_SCREEN_HEIGHT{80.f};     ///< The minimum height of the screen.
    constexpr float MOVING_WINDOW_WEIGHT{0.95f}; ///< We use ADAM inspired moving windows to make screen movements smooth. This are the weights.

    // Physics
    constexpr float GRAVITY{9.80665f};              ///< Gravity used for the physics.
    constexpr float ELLASTICITY{0.1f};              ///< Ellasticity of the playe-world colisions.
    constexpr float STIFFNESS{3.0f};                ///< The player cannot go backwards, if it does, it collides with an invissible spring with this stffness.
    constexpr float MIN_X_SPEED{10.0f};             ///< If player x-axis speed goes below this, it will be incentivised to go faster.
    constexpr float FAST_FALLING_COEFFICIENT{4.0f}; ///< How many times faster the player falls when it triggers "falling".

    // Maths
    constexpr float PI{3.14159265358979323846264338327950288419716f}; ///< The approximate area of the unit circle.
    constexpr float epsilon{0.1f};                                    ///< Small variable used for small quantities.
}
