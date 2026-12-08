#ifndef PONG_GAME_H
#define PONG_GAME_H

#include <SFML/Graphics.hpp>
#include "Ball.h"
#include "Paddle.h"
#include "Score.h"

/**
 * Runs the Pong game and manages its screens and game states.
 */
class Game
{
public:
    explicit Game(sf::RenderWindow& window);
    ~Game();

    bool init();
    void update(float dt);
    void render();
    void keyPressed(const sf::Event::KeyPressed& keyPressEvent);

private:
    enum class GameState
    {
        Menu,
        Playing,
        Paused,
        GameOver
    };

    void startGame();
    void updateScoreText();
    void drawCourt();

    sf::RenderWindow& m_window;
    Paddle m_leftPaddle;
    Paddle m_rightPaddle;
    Ball m_ball;
    Score m_score;
    sf::Font m_font;

    sf::Text* m_titleText;
    sf::Text* m_menuText;
    sf::Text* m_scoreText;
    sf::Text* m_messageText;
    sf::Text* m_helpText;

    GameState m_state;
    float m_windowWidth;
    float m_windowHeight;
};

#endif
