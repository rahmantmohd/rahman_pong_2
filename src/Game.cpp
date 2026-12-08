#include "Game.h"
#include <cstdio>

Game::Game(sf::RenderWindow& window)
    : m_window(window),
      m_leftPaddle(35.0f, 305.0f, sf::Color(70, 210, 255)),
      m_rightPaddle(1027.0f, 305.0f, sf::Color(255, 105, 125)),
      m_titleText(nullptr),
      m_menuText(nullptr),
      m_scoreText(nullptr),
      m_messageText(nullptr),
      m_helpText(nullptr),
      m_state(GameState::Menu),
      m_windowWidth(1080.0f),
      m_windowHeight(720.0f)
{
}

Game::~Game()
{
    delete m_titleText;
    delete m_menuText;
    delete m_scoreText;
    delete m_messageText;
    delete m_helpText;
}

bool Game::init()
{
    if (!m_font.openFromFile("Data/Fonts/OpenSans-Bold.ttf"))
    {
        return false;
    }

    m_titleText = new sf::Text(m_font, "PONG", 76);
    m_menuText = new sf::Text(m_font, "Press ENTER to play", 27);
    m_scoreText = new sf::Text(m_font, "0                 0", 42);
    m_messageText = new sf::Text(m_font, "", 38);
    m_helpText = new sf::Text(m_font, "", 19);

    m_titleText->setFillColor(sf::Color::White);
    m_titleText->setPosition(sf::Vector2f(440.0f, 175.0f));

    m_menuText->setFillColor(sf::Color(220, 225, 235));
    m_menuText->setPosition(sf::Vector2f(390.0f, 350.0f));

    m_scoreText->setFillColor(sf::Color::White);
    m_scoreText->setPosition(sf::Vector2f(445.0f, 28.0f));

    m_messageText->setFillColor(sf::Color::White);
    m_messageText->setPosition(sf::Vector2f(300.0f, 285.0f));

    m_helpText->setFillColor(sf::Color(165, 175, 195));
    m_helpText->setPosition(sf::Vector2f(245.0f, 500.0f));

    return true;
}

void Game::startGame()
{
    m_score.reset();
    m_leftPaddle.reset((m_windowHeight - 110.0f) / 2.0f);
    m_rightPaddle.reset((m_windowHeight - 110.0f) / 2.0f);
    m_ball.reset(1);
    updateScoreText();
    m_state = GameState::Playing;
}

void Game::updateScoreText()
{
    char scoreBuffer[40];
    std::snprintf(
        scoreBuffer,
        sizeof(scoreBuffer),
        "%d                 %d",
        m_score.getPlayerOneScore(),
        m_score.getPlayerTwoScore());

    m_scoreText->setString(sf::String(scoreBuffer));
}

void Game::update(float dt)
{
    if (m_state != GameState::Playing)
    {
        return;
    }

    m_leftPaddle.update(
        dt,
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W),
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S),
        m_windowHeight);

    m_rightPaddle.update(
        dt,
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up),
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down),
        m_windowHeight);

    m_ball.update(dt, m_windowHeight);
    m_ball.checkPaddleCollision(m_leftPaddle, true);
    m_ball.checkPaddleCollision(m_rightPaddle, false);

    sf::Vector2f ballPosition = m_ball.getPosition();

    if (ballPosition.x + m_ball.getRadius() < 0.0f)
    {
        m_score.addPoint(2);
        updateScoreText();

        if (m_score.getWinner() == 0)
        {
            m_ball.reset(-1);
        }
        else
        {
            m_state = GameState::GameOver;
        }
    }
    else if (ballPosition.x - m_ball.getRadius() > m_windowWidth)
    {
        m_score.addPoint(1);
        updateScoreText();

        if (m_score.getWinner() == 0)
        {
            m_ball.reset(1);
        }
        else
        {
            m_state = GameState::GameOver;
        }
    }
}

void Game::drawCourt()
{
    for (int y = 15; y < static_cast<int>(m_windowHeight); y += 32)
    {
        sf::RectangleShape dash(sf::Vector2f(3.0f, 17.0f));
        dash.setPosition(sf::Vector2f(
            m_windowWidth / 2.0f - 1.5f,
            static_cast<float>(y)));
        dash.setFillColor(sf::Color(75, 85, 105));
        m_window.draw(dash);
    }

    m_window.draw(m_leftPaddle.getShape());
    m_window.draw(m_rightPaddle.getShape());
    m_window.draw(m_ball.getShape());
}

void Game::render()
{
    if (m_state == GameState::Menu)
    {
        m_window.draw(*m_titleText);
        m_window.draw(*m_menuText);

        m_helpText->setString(
            "PLAYER 1: W / S          PLAYER 2: UP / DOWN\n\n"
            "First player to score 5 points wins\n\n"
            "P: Pause during a game       ESC: Menu       Q: Quit");
        m_window.draw(*m_helpText);
    }
    else
    {
        drawCourt();
        m_window.draw(*m_scoreText);

        if (m_state == GameState::Paused)
        {
            m_messageText->setString("PAUSED");
            m_messageText->setPosition(sf::Vector2f(440.0f, 300.0f));
            m_window.draw(*m_messageText);

            m_helpText->setString("Press P to resume   |   ESC for menu   |   Q to quit");
            m_helpText->setPosition(sf::Vector2f(300.0f, 380.0f));
            m_window.draw(*m_helpText);
        }
        else if (m_state == GameState::GameOver)
        {
            if (m_score.getWinner() == 1)
            {
                m_messageText->setString("PLAYER 1 WINS!");
            }
            else
            {
                m_messageText->setString("PLAYER 2 WINS!");
            }

            m_messageText->setPosition(sf::Vector2f(350.0f, 280.0f));
            m_window.draw(*m_messageText);

            m_helpText->setString("Press ENTER to play again   |   ESC for menu   |   Q to quit");
            m_helpText->setPosition(sf::Vector2f(245.0f, 365.0f));
            m_window.draw(*m_helpText);
        }
        else
        {
            m_helpText->setString("P1: W / S                         P2: UP / DOWN");
            m_helpText->setPosition(sf::Vector2f(375.0f, 680.0f));
            m_window.draw(*m_helpText);
        }
    }
}

void Game::keyPressed(const sf::Event::KeyPressed& keyPressEvent)
{
    if (keyPressEvent.code == sf::Keyboard::Key::Q)
    {
        m_window.close();
    }
    else if (keyPressEvent.code == sf::Keyboard::Key::Escape)
    {
        if (m_state == GameState::Menu)
        {
            m_window.close();
        }
        else
        {
            m_state = GameState::Menu;
        }
    }
    else if (keyPressEvent.code == sf::Keyboard::Key::Enter)
    {
        if (m_state == GameState::Menu || m_state == GameState::GameOver)
        {
            startGame();
        }
    }
    else if (keyPressEvent.code == sf::Keyboard::Key::P)
    {
        if (m_state == GameState::Playing)
        {
            m_state = GameState::Paused;
        }
        else if (m_state == GameState::Paused)
        {
            m_state = GameState::Playing;
        }
    }
}
