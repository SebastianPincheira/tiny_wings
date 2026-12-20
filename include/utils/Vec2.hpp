#pragma once
#include <cmath>

struct Vec2
{
    float x{}; ///< First coornidate
    float y{}; ///< Second coornidate

    /**
     * @brief Default initializes a Vec2.
     *
     */
    Vec2();

    /**
     * @brief Initializes a Vec2.
     *
     * @param x Vec2 first coordinate.
     * @param y Vec2 second coordinate
     */
    Vec2(float x, float y);

    /**
     * @brief Adds a Vec2 to the current Vec2.
     *
     * @param rhs Vec2 being added.
     * @returns A copy of the result.
     */
    Vec2 operator+(const Vec2 &rhs) const;

    /**
     * @brief Substracts a Vec2 to the current Vec2.
     *
     * @param rhs Vec2 being substracted.
     * @returns A copy of the result.
     */
    Vec2 operator-(const Vec2 &rhs) const;

    /**
     * @brief Inner product of current Vec2 with some other Vec2
     *
     * @param rhs Vec2 to multiply with.
     * @returns A copy of the result.
     */
    float operator*(const Vec2 &rhs) const;

    /**
     * @brief 2-Norm of self.
     *
     */
    float norm() const;

    /**
     * @brief Normalizes self.
     *
     */
    Vec2 normalized() const;

    /**
     * @brief Define the += operation for Vec2 by casting it component wise.
     *
     * @param rhs Vec2 to add to the current definition.
     */
    void operator+=(const Vec2 &rhs);
};

/**
 * @brief Right scalar multiplication.
 *
 * @param v Vector
 * @param s Scalar
 */
inline Vec2 operator*(const Vec2 &v, float s)
{
    return {v.x * s, v.y * s};
}
/**
 * @brief Left scalar multiplication.
 *
 * @param s Scalar
 * @param v Vector
 */
inline Vec2 operator*(float s, const Vec2 &v)
{
    return v * s;
}

/**
 * @brief Right scalar division.
 *
 * @param v Vector
 * @param s Scalar
 */
inline Vec2 operator/(const Vec2 &v, float s)
{
    return v * (1 / s);
}
/**
 * @brief Left scalar division.
 *
 * @param s Scalar
 * @param v Vector
 */
inline Vec2 operator/(float s, const Vec2 &v)
{
    return v / s;
}
