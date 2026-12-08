#include "Ball.h"
#include <cmath>

Ball::Ball()
    : m_shape(10.0f),
      m_velocity(360.0f, 150.0f),
      m_radius(10.0f),
      m_startSpeed(360.0f)
{
    m_shape.setOrigin(sf::Vector2f(m_radius, m_radius));
    m_shape.setPosition(sf::Vector2f(540.0f, 360.0f));
    m_shape.setFillColor(sf::Color::White);
}

void Ball::update(float dt, float windowHeight)
{
    sf::Vector2f position = m_shape.getPosition();
    position.x += m_velocity.x * dt;
    position.y += m_velocity.y * dt;
    m_shape.setPosition(position);

    if (position.y - m_radius <= 0.0f && m_velocity.y < 0.0f)
    {
        m_velocity.y = -m_velocity.y;
        m_shape.setPosition(sf::Vector2f(position.x, m_radius));
    }

    if (position.y + m_radius >= windowHeight && m_velocity.y > 0.0f)
    {
        m_velocity.y = -m_velocity.y;
        m_shape.setPosition(sf::Vector2f(position.x, windowHeight - m_radius));
    }
}

void Ball::checkPaddleCollision(const Paddle& paddle, bool isLeftPaddle)
{
    sf::Vector2f ballPosition = m_shape.getPosition();
    sf::Vector2f paddlePosition = paddle.getShape().getPosition();
    sf::Vector2f paddleSize = paddle.getShape().getSize();

    bool overlapsX = ballPosition.x + m_radius >= paddlePosition.x
        && ballPosition.x - m_radius <= paddlePosition.x + paddleSize.x;
    bool overlapsY = ballPosition.y + m_radius >= paddlePosition.y
        && ballPosition.y - m_radius <= paddlePosition.y + paddleSize.y;

    if (overlapsX && overlapsY)
    {
        bool movingTowardsPaddle = (isLeftPaddle && m_velocity.x < 0.0f)
            || (!isLeftPaddle && m_velocity.x > 0.0f);

        if (movingTowardsPaddle)
        {
            float paddleCentre = paddlePosition.y + paddleSize.y / 2.0f;
            float hitPosition = (ballPosition.y - paddleCentre)
                / (paddleSize.y / 2.0f);

            if (hitPosition < -1.0f)
            {
                hitPosition = -1.0f;
            }

            if (hitPosition > 1.0f)
            {
                hitPosition = 1.0f;
            }

            float currentSpeed = std::sqrt(
                m_velocity.x * m_velocity.x
                + m_velocity.y * m_velocity.y);

            currentSpeed *= 1.04f;

            const float maxAngle = 0.95f;
            float angle = hitPosition * maxAngle;
            float direction = isLeftPaddle ? 1.0f : -1.0f;

            m_velocity.x = direction * currentSpeed * std::cos(angle);
            m_velocity.y = currentSpeed * std::sin(angle);

            if (isLeftPaddle)
            {
                m_shape.setPosition(sf::Vector2f(
                    paddlePosition.x + paddleSize.x + m_radius,
                    ballPosition.y));
            }
            else
            {
                m_shape.setPosition(sf::Vector2f(
                    paddlePosition.x - m_radius,
                    ballPosition.y));
            }
        }
    }
}

void Ball::reset(int direction)
{
    m_shape.setPosition(sf::Vector2f(540.0f, 360.0f));
    m_velocity.x = m_startSpeed * static_cast<float>(direction);
    m_velocity.y = 125.0f;
}

const sf::CircleShape& Ball::getShape() const
{
    return m_shape;
}

sf::Vector2f Ball::getPosition() const
{
    return m_shape.getPosition();
}

float Ball::getRadius() const
{
    return m_radius;
}
