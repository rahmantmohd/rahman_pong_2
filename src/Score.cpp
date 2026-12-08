#include "Score.h"

Score::Score()
    : m_playerOneScore(0),
      m_playerTwoScore(0),
      m_pointsToWin(5)
{
}

void Score::reset()
{
    m_playerOneScore = 0;
    m_playerTwoScore = 0;
}

void Score::addPoint(int player)
{
    if (player == 1 && getWinner() == 0)
    {
        ++m_playerOneScore;
    }
    else if (player == 2 && getWinner() == 0)
    {
        ++m_playerTwoScore;
    }
}

int Score::getPlayerOneScore() const
{
    return m_playerOneScore;
}

int Score::getPlayerTwoScore() const
{
    return m_playerTwoScore;
}

int Score::getWinner() const
{
    if (m_playerOneScore >= m_pointsToWin)
    {
        return 1;
    }

    if (m_playerTwoScore >= m_pointsToWin)
    {
        return 2;
    }

    return 0;
}
