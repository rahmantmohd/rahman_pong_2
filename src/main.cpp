#include "Game.h"

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({1080, 720}),
        "Pong - Two Player Arcade");

    window.setFramerateLimit(60);

    Game game(window);

    if (!game.init())
    {
        return 1;
    }

    sf::Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                game.keyPressed(*keyPressed);
            }
        }

        game.update(dt);

        window.clear(sf::Color(12, 16, 28));
        game.render();
        window.display();
    }

    return 0;
}
