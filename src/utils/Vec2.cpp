#include "utils/Vec2.hpp"

Vec2::Vec2() = default;

Vec2::Vec2(float x, float y)
    : x{x}, y{y}
{
}

Vec2 Vec2::operator+(const Vec2 &rhs) const
{
    return {
        x + rhs.x,
        y + rhs.y};
}

Vec2 Vec2::operator-(const Vec2 &rhs) const
{
    return {
        x - rhs.x,
        y - rhs.y};
}

float Vec2::operator*(const Vec2 &rhs) const
{
    return x * rhs.x + y * rhs.y;
}

float Vec2::norm() const
{
    return std::sqrt((*this) * (*this));
}

Vec2 Vec2::normalized() const
{
    return (*this) / (this->norm());
}

void Vec2::operator+=(const Vec2 &rhs)
{
    x += rhs.x;
    y += rhs.y;
}
