#include <iostream>
#include <SFML/Graphics.hpp>

int main()
{
    // create the window
    sf::RenderWindow window(sf::VideoMode({800, 600}), "My window");

    // run the program as long as the window is open
    while (window.isOpen()) {
        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent())
        {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // clear the window with black color
        window.clear(sf::Color::Black);

        // draw everything here...
        sf::CircleShape circle(100);
        circle.setPosition({590,390});
        circle.setFillColor(sf::Color(250, 100, 50));
        sf::CircleShape circle2(100);
        circle2.setPosition({11,11});
        circle2.setFillColor(sf::Color(24,24,120));
        window.draw(circle);
        window.draw(circle2);

        sf::RectangleShape rectangle({100,200});
        rectangle.setPosition({400,300});
        rectangle.setFillColor(sf::Color::White);
        window.draw(rectangle);
        // end the current frame
        window.display();
    }
}