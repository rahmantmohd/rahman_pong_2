#ifndef PONG_BALL_H
#define PONG_BALL_H

#include <SFML/Graphics.hpp>
#include "Paddle.h"

/**
 * Represents the ball, its movement and its collision behaviour.
 */
class Ball
{
public:
    Ball();

    /**
     * Moves the ball and handles collisions with the top and bottom walls.
     *
     * @param dt Time since the previous frame.
     * @param windowHeight Height of the game window.
     */
    void update(float dt, float windowHeight);

    /**
     * Checks for overlap with a paddle and changes the ball direction.
     *
     * @param paddle Paddle to check.
     * @param isLeftPaddle True when checking the left paddle.
     */
    void checkPaddleCollision(const Paddle& paddle, bool isLeftPaddle);

    /**
     * Places the ball in the centre and serves it in the chosen direction.
     *
     * @param direction Horizontal direction: -1 or 1.
     */
    void reset(int direction);

    const sf::CircleShape& getShape() const;
    sf::Vector2f getPosition() const;
    float getRadius() const;

private:
    sf::CircleShape m_shape;
    sf::Vector2f m_velocity;
    float m_radius;
    float m_startSpeed;
};

#endif
