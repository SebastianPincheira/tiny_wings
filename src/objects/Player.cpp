#include "objects/Player.hpp"
#include "objects/World.hpp"

Player::Player(float q_x, float q_y, float p_x, float p_y, World &world)
    : m_q{q_x, q_y}, m_p{p_x, p_y}, m_world{world}
{
}

float Player::getSpeed() const
{
    return Utils::norm(m_p);
}
float Player::getRotation() const
{
    return std::atan2(m_p.y, m_p.x);
}
float Player::getHeight() const
{
    return m_q.y - m_world.getHeight(m_q.x);
}

const sf::Vector2f &Player::q() const
{
    return m_q;
}

sf::Vector2f &Player::q()
{
    return m_q;
}

const sf::Vector2f &Player::p() const
{
    return m_p;
}

sf::Vector2f &Player::p()
{
    return m_p;
}

void Player::updateTouchedFloorLastIter()
{
    touchedFloorLastIter = (getHeight() < Config::epsilon);
}

void Player::redirect(float dt)
{
    sf::Vector2f acceleration;
    const sf::Vector2f tangent{m_world.getTangent(m_q.x)};

    //======
    setFalling(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)); // This part will be modified later. It will have to interact with a model that makes the decision
    //======

    const sf::Vector2f actual_gravity{
        m_falling ? Config::FAST_FALLING_COEFFICIENT * m_world.gravity() : m_world.gravity()};
    if (getHeight() >= Config::epsilon) // Not touching floor currently
    {
        acceleration = actual_gravity;
    }
    else // Touching floor currently
    {
        if (not touchedFloorLastIter)
        {
            acceleration = actual_gravity;
            const sf::Vector2f p_parallel{Utils::dot(m_p, tangent) * tangent};
            const sf::Vector2f p_perp{m_p - p_parallel};
            m_p = p_parallel - Config::ELLASTICITY * p_perp;
        }
        else // Touched the floor and is touching the floor
        {
            float tangentAccelerationNorm{
                Utils::dot(actual_gravity, tangent)};
            acceleration = tangentAccelerationNorm * tangent;
            if (
                Utils::normalize(m_p).y <= Utils::sign(m_p.x) * Utils::normalize(tangent).y // Touching and touched floor, slope incresing.
            )
                m_p = Utils::sign(Utils::dot(m_p, tangent)) * getSpeed() * tangent; // We correct the tangent to fit the slope.
        }
    };

    // We incentivise the player to not go less than MIN_X_SPEED
    sf::Vector2f restoration_force{0, 0};
    if (m_p.x < Config::MIN_X_SPEED)
    {
        sf::Vector2f restauration_direction;
        if (getHeight() >= Config::epsilon)
        {
            restauration_direction = sf::Vector2f(1.f, 0.f);
        }
        else
        {
            restauration_direction = tangent;
        }
        restoration_force = Config::STIFFNESS * (Config::MIN_X_SPEED - m_p.x) * restauration_direction;
    }
    m_p += dt * (acceleration + restoration_force);
}

void Player::move(float dt)
{
    updateTouchedFloorLastIter();
    m_q += dt * m_p;

    // Movement correction (in case of going through wall)
    if (getHeight() < 0)
        m_q.y -= getHeight();
}

const World &Player::getWorld() const
{
    return m_world;
}

float Player::getRadius() const
{
    return m_radius;
}

void Player::setFalling(bool falling)
{
    m_falling = falling;
}

bool Player::getFalling() const
{
    return m_falling;
}
