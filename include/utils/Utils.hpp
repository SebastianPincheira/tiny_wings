#pragma once
#include <SFML/Graphics.hpp>

#include <cmath>

namespace Utils
{
    float dot(const sf::Vector2f &v, const sf::Vector2f &u);
    float norm(const sf::Vector2f &v);
    sf::Vector2f normalize(const sf::Vector2f &v);
    float sign(float x);
    float abs(float x);
    float max(float x, float y);
    float min(float x, float y);
}
