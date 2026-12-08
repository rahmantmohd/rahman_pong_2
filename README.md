# PongSFML

A two-player Pong game using C++ and SFML 3.1, based on the supplied university template.

## Requirements

- CMake 3.16 or newer
- A C++20 compiler
- Git (CMake uses FetchContent to download SFML 3.1.0 on the first configure)
- An internet connection for the initial SFML download

## Build

Open a terminal in the project root and run:

```bash
cmake -S . -B build
cmake --build build
```

Run the executable from the build output directory. The CMake project copies the `Data` folder into the build directory so the font can be loaded at runtime.

On Windows with Visual Studio, the same project can be opened as a CMake project by opening the folder in Visual Studio.

## Controls

- Player 1: W / S
- Player 2: Up / Down arrows
- Enter: Start or replay
- P: Pause / resume
- Escape: Return to menu; from the menu, close the game
- Q: Quit at any time

## Project structure

```text
src/
    main.cpp
    Game.h / Game.cpp
    Paddle.h / Paddle.cpp
    Ball.h / Ball.cpp
    Score.h / Score.cpp
Data/
    Fonts/
Planning/
    Planning_Documentation.md
```

See `Planning/Planning_Documentation.md` for the UML class diagram, collision detection pseudocode, flowchart and test checklist.

## Before submitting

Build and run the game on the computer you will use for the demonstration. Complete the testing checklist, record your own gameplay video, and make sure your university staff have access to your GitHub repository.
