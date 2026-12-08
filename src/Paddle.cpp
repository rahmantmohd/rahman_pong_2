#include "Paddle.h"

Paddle::Paddle(float x, float y, sf::Color colour)
    : m_shape(sf::Vector2f(18.0f, 110.0f)),
      m_speed(430.0f)
{
    m_shape.setPosition(sf::Vector2f(x, y));
    m_shape.setFillColor(colour);
}

void Paddle::update(float dt, bool moveUp, bool moveDown, float windowHeight)
{
    sf::Vector2f position = m_shape.getPosition();

    if (moveUp)
    {
        position.y -= m_speed * dt;
    }

    if (moveDown)
    {
        position.y += m_speed * dt;
    }

    if (position.y < 0.0f)
    {
        position.y = 0.0f;
    }

    if (position.y + m_shape.getSize().y > windowHeight)
    {
        position.y = windowHeight - m_shape.getSize().y;
    }

    m_shape.setPosition(position);
}

void Paddle::reset(float y)
{
    sf::Vector2f position = m_shape.getPosition();
    position.y = y;
    m_shape.setPosition(position);
}

const sf::RectangleShape& Paddle::getShape() const
{
    return m_shape;
}
