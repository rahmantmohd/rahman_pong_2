# Pong Game – Planning Documentation

## 1. Game overview

This project is a two-player Pong game written in C++ using SFML 3.1. The game has a menu, a playing state, a pause state and a game-over state. The first player to reach five points wins.

## 2. Controls

| Key | Action |
|---|---|
| W / S | Move Player 1 paddle up / down |
| Up / Down arrows | Move Player 2 paddle up / down |
| Enter | Start or replay |
| P | Pause or resume |
| Escape | Return to the menu (or quit from the menu) |
| Q | Quit from any screen |

## 3. Class design

The implementation uses four main classes.

- `Game` manages the window interaction, game states, input, updating and drawing.
- `Paddle` stores a paddle shape and controls its movement and screen boundaries.
- `Ball` stores the ball shape and velocity and performs wall and paddle collision checks.
- `Score` stores both scores and determines whether a player has won.

### UML class diagram

```mermaid
classDiagram
    class Game {
        -RenderWindow& m_window
        -Paddle m_leftPaddle
        -Paddle m_rightPaddle
        -Ball m_ball
        -Score m_score
        -GameState m_state
        +init() bool
        +update(float dt) void
        +render() void
        +keyPressed(KeyPressed) void
        -startGame() void
        -updateScoreText() void
        -drawCourt() void
    }

    class Paddle {
        -RectangleShape m_shape
        -float m_speed
        +update(float, bool, bool, float) void
        +reset(float) void
        +getShape() RectangleShape
    }

    class Ball {
        -CircleShape m_shape
        -Vector2f m_velocity
        -float m_radius
        -float m_startSpeed
        +update(float, float) void
        +checkPaddleCollision(Paddle, bool) void
        +reset(int) void
        +getPosition() Vector2f
    }

    class Score {
        -int m_playerOneScore
        -int m_playerTwoScore
        -int m_pointsToWin
        +reset() void
        +addPoint(int) void
        +getWinner() int
    }

    Game *-- Paddle
    Game *-- Ball
    Game *-- Score
    Ball ..> Paddle : checks collision
```

## 4. Collision detection algorithm

The ball is represented by a circle. Each paddle is represented by a rectangle. Collision detection is implemented using the positions and dimensions of these shapes rather than a physics library.

### Paddle collision pseudocode

```text
GET the ball centre and radius
GET the paddle position and dimensions

CHECK whether the ball's left/right edges overlap
the paddle's left/right edges

CHECK whether the ball's top/bottom edges overlap
the paddle's top/bottom edges

IF both horizontal and vertical overlap are true
    CHECK that the ball is moving towards this paddle

    IF it is moving towards the paddle
        CALCULATE where the ball hit the paddle
        CHANGE the horizontal velocity direction
        ADJUST the vertical velocity using the hit position
        MOVE the ball just outside the paddle
    END IF
END IF
```

### Wall collision pseudocode

```text
MOVE the ball using its velocity and delta time

IF the top of the ball reaches the top wall
    REVERSE vertical velocity
END IF

IF the bottom of the ball reaches the bottom wall
    REVERSE vertical velocity
END IF
```

### Collision flowchart

```mermaid
flowchart TD
    A([Start collision check]) --> B[Read ball and paddle positions]
    B --> C{Do horizontal and vertical bounds overlap?}
    C -- No --> H([Finish])
    C -- Yes --> D{Is the ball moving towards the paddle?}
    D -- No --> H
    D -- Yes --> E[Calculate hit position on paddle]
    E --> F[Reverse horizontal direction and adjust vertical velocity]
    F --> G[Move ball outside paddle to prevent repeated collision]
    G --> H
```

## 5. Main game flow

```text
START
  LOAD font and initialise game objects
  SHOW menu

  WHILE window is open
      READ window and keyboard events

      IF quit requested
          CLOSE window
      END IF

      IF game is playing
          UPDATE paddle positions
          UPDATE ball position
          CHECK wall collisions
          CHECK paddle collisions
          CHECK whether a point was scored

          IF a player reaches five points
              SHOW game-over screen
          END IF
      END IF

      DRAW the current screen
  END WHILE

END
```

## 6. Scoring

- If the ball passes the left edge, Player 2 receives one point.
- If the ball passes the right edge, Player 1 receives one point.
- The ball returns to the centre after a point.
- The game ends when either score reaches five.

## 7. Testing checklist

- [ ] The menu appears when the program starts.
- [ ] Enter starts a new game.
- [ ] W and S move the left paddle.
- [ ] Up and Down move the right paddle.
- [ ] Both paddles remain inside the window.
- [ ] The ball bounces off the top and bottom walls.
- [ ] The ball bounces off both paddles.
- [ ] Paddle hit position changes the ball's bounce angle.
- [ ] A missed ball awards a point to the correct player.
- [ ] The score is displayed correctly.
- [ ] The first player to five points wins.
- [ ] Enter starts another match after the game ends.
- [ ] Escape returns to the menu.
- [ ] Q quits from any screen.

## 8. Implementation notes

The game uses SFML for window management, drawing, keyboard input and timing. Paddle collision detection and scoring rules are implemented in the project's own C++ classes. No third-party physics library, smart pointers, or STL containers are used.

The supplied SFML 3 template uses `std::optional` for its event polling API; this is retained because `sf::RenderWindow::pollEvent()` in SFML 3 returns an optional event.
