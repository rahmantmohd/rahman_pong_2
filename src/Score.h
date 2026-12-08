#ifndef PONG_SCORE_H
#define PONG_SCORE_H

/**
 * Stores both players' scores and checks the win condition.
 */
class Score
{
public:
    Score();

    void reset();
    void addPoint(int player);
    int getPlayerOneScore() const;
    int getPlayerTwoScore() const;
    int getWinner() const;

private:
    int m_playerOneScore;
    int m_playerTwoScore;
    int m_pointsToWin;
};

#endif
