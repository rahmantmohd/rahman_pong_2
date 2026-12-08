#ifndef PONG_PADDLE_H
#define PONG_PADDLE_H

#include <SFML/Graphics.hpp>

/**
 * Represents a player paddle and handles its movement.
 */
class Paddle
{
public:
    /**
     * Creates a paddle at the supplied position.
     *
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param colour Paddle colour.
     */
    Paddle(float x, float y, sf::Color colour);

    /**
     * Moves the paddle while keeping it inside the window.
     *
     * @param dt Time since the previous frame.
     * @param moveUp True when the up control is held.
     * @param moveDown True when the down control is held.
     * @param windowHeight Height of the game window.
     */
    void update(float dt, bool moveUp, bool moveDown, float windowHeight);

    /**
     * Resets the paddle to its starting vertical position.
     *
     * @param y Starting vertical position.
     */
    void reset(float y);

    const sf::RectangleShape& getShape() const;

private:
    sf::RectangleShape m_shape;
    float m_speed;
};

#endif
