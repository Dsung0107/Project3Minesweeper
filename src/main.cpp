#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <SFML/Graphics.hpp>
using namespace std;

struct Config {
    int rowCount;
    int colCount;
    int mineCount;

    Config() {
        ifstream file("files/config.cfg");
        if (!file.is_open()) {
            cerr << "Error opening config file." << endl;
            rowCount = 16;
            colCount = 25;
            mineCount = 50;
        }
        else {
            file >> colCount >> rowCount >> mineCount;
            file.close();
        }
    }
};
void setText(sf::Text &text, float x, float y){
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.position + textRect.size/2.0f);
    text.setPosition(sf::Vector2f(x, y));
}
bool runWelcome(const Config& config, string& playerName) {
    unsigned int welcomeY = (config.rowCount * 32) + 100;
    unsigned int welcomeX = (config.colCount * 32);
    //welcome message
    const sf::Font font("files/font.ttf");
    sf::Text welcomeText(font, "WELCOME TO MINESWEEPER!", 24);
    welcomeText.setFillColor(sf::Color::White);
    welcomeText.setStyle(sf::Text::Bold | sf::Text::Underlined);
    setText(welcomeText, static_cast<float>(welcomeX)/2, static_cast<float>(welcomeY)/2 - 150 );
    //enter name text
    sf::Text enterNameText(font, "Enter your name:", 20);
    enterNameText.setFillColor(sf::Color::White);
    enterNameText.setStyle(sf::Text::Bold);
    setText(enterNameText, static_cast<float>(welcomeX)/2, static_cast<float>(welcomeY)/2 - 75);
    //entered name text
    string typed = playerName + '|';
    sf::Text entered(font, typed, 18);
    entered.setFillColor(sf::Color::Yellow);
    entered.setStyle(sf::Text::Bold);
    setText(entered, static_cast<float>(welcomeX)/2, static_cast<float>(welcomeY)/2 - 45);


    // create the window
    sf::RenderWindow welcomeWindow(sf::VideoMode({welcomeX, welcomeY}), "Minesweeper", sf::Style::Close);
    while (welcomeWindow.isOpen()) {
        //update entered
        entered.setString(playerName + '|');
        setText(entered, static_cast<float>(welcomeX)/2, static_cast<float>(welcomeY)/2 - 45);

        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = welcomeWindow.pollEvent())
        {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>()) {
                welcomeWindow.close();
                return false;
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    if (!playerName.empty()) { //close if name is valid and user pressed enter
                        welcomeWindow.close();
                        return true;
                    }
                }
                if (keyPressed->code == sf::Keyboard::Key::Backspace) {
                    if (!playerName.empty()) { //remove back character when backspace is pressed
                        playerName.pop_back();
                    }
                }

            }
            if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                char32_t c = textEntered->unicode;
                if ( ( c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ) { //check if textentered is alphabet
                    if (playerName.empty()) { //first letter uppercased
                        c = toupper(static_cast<unsigned char>(c));
                    }
                    else { //make everything else lowercase
                        c = tolower(static_cast<unsigned char>(c));
                    }
                    if (playerName.size() < 10) { //cap it at 10 characters
                        playerName.push_back(static_cast<char>(c));
                    }
                }
            }



        }

        // window background fill
        welcomeWindow.clear(sf::Color::Blue);

        // draw
        welcomeWindow.draw(welcomeText);
        welcomeWindow.draw(enterNameText);
        welcomeWindow.draw(entered);

        // end the current frame
        welcomeWindow.display();
    }
    return false;
}
bool runGame(const Config& config, string& playerName) {
    unsigned int gameY = (config.rowCount * 32) + 100;
    unsigned int gameX = (config.colCount * 32);
    //welcome message
    const sf::Font font("files/font.ttf");
    sf::Text gameText(font, "tha game", 24);
    gameText.setFillColor(sf::Color::White);
    gameText.setStyle(sf::Text::Bold | sf::Text::Underlined);
    setText(gameText, static_cast<float>(gameX)/2, static_cast<float>(gameY)/2 - 150 );


    // create the window
    sf::RenderWindow gameWindow(sf::VideoMode({gameX, gameY}), "Minesweeper", sf::Style::Close);
    while (gameWindow.isOpen()) {

        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = gameWindow.pollEvent())
        {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>()) {
                gameWindow.close();
                return false;
            }

        }

        // window background fill
        gameWindow.clear(sf::Color::Blue);

        // draw
        gameWindow.draw(gameText);
        // end the current frame
        gameWindow.display();
    }
    return false;
}
int main()
{
    Config config;
    string playerName;
    if (bool runGameBool = runWelcome(config, playerName)) {
        bool runLeaderBoardBool = runGame(config, playerName);
        cout<<"running the game"<<endl;
    }

}