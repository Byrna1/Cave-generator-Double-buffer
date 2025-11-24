#include <SFML/Graphics.hpp>
#include "Cave.h"

int main()
{
    //Declare window dimension as constants to avoid magic numbers
    constexpr int WIN_WIDTH = 800;
    constexpr int WIN_HEIGHT = 600;

    // Create the main window
    sf::RenderWindow window(sf::VideoMode({ WIN_WIDTH, WIN_HEIGHT}), "SFML Program");

    //Create a circle of radius 100 and set its fill colour
    /*sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);*/

    Cave cave1(75, 50);


    // Start the game loop
    // And keep it running until the window is closed
    while (window.isOpen())
    {
        //Process events
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        window.clear();     //Clear screen

        cave1.draw(window, 12);

        //window.draw(shape); //Draw circle
        window.display();   //Update screen
    }

    return EXIT_SUCCESS;
}