#include <iostream>
#include <fstream>
#include <map>
#include <sstream>
#include <vector>
#include <string>
#include <random>
#include <iomanip>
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
class Board {
private:
    struct Cell {
        bool revealed;
        bool mine;
        bool flagged;
        Cell() {
            revealed = false;
            mine = false;
            flagged = false;

        }
        Cell(bool isRevealed, bool isMine, bool isFlagged) {
            revealed = isRevealed;
            mine = isMine;
            flagged = isFlagged;

        }
    };
    vector<vector<Cell>> board;
    int mineCount;
    int rowCount;
    int colCount;
    int minesLeft;


public:

    Board(const Config& config) {
        mineCount = config.mineCount;
        rowCount = config.rowCount;
        colCount = config.colCount;
        minesLeft = mineCount;


        for (int row = 0; row < rowCount; ++row) {
            vector<Cell> boardRow;
            for (int col = 0; col < colCount; ++col) {
                Cell cell;
                boardRow.push_back(cell);
            }
            board.push_back(boardRow);
        }

        randomizeMines();
    }

    void randomizeMines() {
        for (int row = 0; row < rowCount; ++row) {
            for (int col = 0; col < colCount; ++col) {
                if (board[row][col].mine == true) {
                    board[row][col].mine = false;
                }
                board[row][col].revealed = false;
                board[row][col].flagged = false;
            }
        }
        mt19937 gen(random_device{}());
        uniform_int_distribution<int> rowDist(0, rowCount - 1);
        uniform_int_distribution<int> colDist(0, colCount - 1);
        for (int i = 0; i < mineCount; ++i) {
            bool minePlaced = false;
            while (minePlaced == false) {
                int r = rowDist(gen);
                int c = colDist(gen);
                if (board[r][c].mine != true) {
                    board[r][c].mine = true;
                    minePlaced = true;
                }
            }
        }
        minesLeft = mineCount;
    }
    void printBoard() {
        for (int row = 0; row < rowCount; ++row) {
            for (int col = 0; col < colCount; ++col) {
                if (board[row][col].mine == true) {
                    cout << "*";
                }
                else {
                    cout<<"_";
                }
            }
            cout<<endl;
        }
    }
    int getMinesLeft() {
        return minesLeft;
    }
    void reveal(int row, int col) {
        board[row][col].revealed = true;
    }
    bool isRevealed(int row, int col) {
        return board[row][col].revealed;
    }
    bool isMine(int row, int col) {
        return board[row][col].mine;
    }
    void flag(int row, int col) {
        board[row][col].flagged = true;
        minesLeft--;
    }
    void unflag(int row, int col) {
        board[row][col].flagged = false;
        minesLeft++;
    }
    bool isFlagged(int row, int col) {
        return board[row][col].flagged;
    }
    int getNumber(int row, int col) {
        int count = 0;
        if (!board[row][col].mine) {
            if (row == 0 && col == 0) {
                if (board[row][col+1].mine) {
                    count++;
                }
                if (board[row+1][col+1].mine) {
                    count++;
                }
                if (board[row+1][col].mine) {
                    count++;
                }
            }
            else if (row==0 && col == colCount-1) {
                if (board[row+1][col-1].mine) {
                    count++;
                }
                if (board[row][col-1].mine) {
                    count++;
                }
                if (board[row+1][col].mine) {
                    count++;
                }
            }
            else if (row == rowCount-1 && col == 0) {
                if (board[row-1][col].mine) {
                    count++;
                }
                if (board[row-1][col+1].mine) {
                    count++;
                }
                if (board[row][col+1].mine) {
                    count++;
                }
            }
            else if (row == rowCount - 1 && col == colCount - 1) {
                if (board[row][col-1].mine) {
                    count++;
                }
                if (board[row-1][col-1].mine) {
                    count++;
                }
                if (board[row-1][col].mine) {
                    count++;
                }
            }
            else if (row == 0) {
                if (board[row][col-1].mine) {
                    count++;
                }
                if (board[row][col+1].mine) {
                    count++;
                }
                if (board[row+1][col-1].mine) {
                    count++;
                }
                if (board[row+1][col+1].mine) {
                    count++;
                }
                if (board[row+1][col].mine) {
                    count++;
                }
            }
            else if (col == 0) {
                if (board[row-1][col].mine) {
                    count++;
                }
                if (board[row+1][col].mine) {
                    count++;
                }
                if (board[row-1][col+1].mine) {
                    count++;
                }
                if (board[row][col+1].mine) {
                    count++;
                }
                if (board[row+1][col+1].mine) {
                    count++;
                }
            }
            else if (row == rowCount -1) {
                if (board[row][col-1].mine) {
                    count++;
                }
                if (board[row-1][col-1].mine) {
                    count++;
                }
                if (board[row-1][col].mine) {
                    count++;
                }
                if (board[row-1][col+1].mine) {
                    count++;
                }
                if (board[row][col+1].mine) {
                    count++;
                }
            }
            else if (col == colCount - 1) {
                if (board[row][col-1].mine) {
                    count++;
                }
                if (board[row-1][col-1].mine) {
                    count++;
                }
                if (board[row-1][col].mine) {
                    count++;
                }
                if (board[row+1][col-1].mine) {
                    count++;
                }
                if (board[row+1][col].mine) {
                    count++;
                }
            }

            else {
                if (board[row][col-1].mine) {
                    count++;
                }
                if (board[row-1][col-1].mine) {
                    count++;
                }
                if (board[row-1][col].mine) {
                    count++;
                }
                if (board[row][col+1].mine) {
                    count++;
                }
                if (board[row+1][col+1].mine) {
                    count++;
                }
                if (board[row+1][col].mine) {
                    count++;
                }
                if (board[row+1][col-1].mine) {
                    count++;
                }
                if (board[row-1][col+1].mine) {
                    count++;
                }
            }
        }
        return count;
    }
    bool checkWon() {
        for (int row = 0; row < rowCount; row++) {
            for (int col = 0; col < colCount; col++) {
                if (board[row][col].mine && board[row][col].revealed) {
                    return false;
                }
                if (!board[row][col].mine && (!board[row][col].revealed || board[row][col].flagged)) {
                    return false;
                }
            }
        }
        minesLeft = 0;
        return true;
    }
    void revealCascade(int row, int col) {
        if (row < 0 || row >= rowCount || col < 0 || col >= colCount) {
            return;
        }
        if (board[row][col].revealed || board[row][col].flagged || board[row][col].mine) {
            return;
        }
        reveal(row,col);
        if (getNumber(row,col) == 0) {
            revealCascade(row-1,col-1);
            revealCascade(row-1,col);
            revealCascade(row-1,col+1);
            revealCascade(row,col-1);
            revealCascade(row,col+1);
            revealCascade(row+1,col-1);
            revealCascade(row+1,col);
            revealCascade(row+1,col+1);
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
multimap<string, string> leaderboardRead() {
    multimap<string, string> entries;
    ifstream file;
    file.open("files/leaderboard.txt");
    if (!file.is_open()) {
        cerr << "Error opening leaderboard file" << endl;
    }
    else {
        for (string line; getline(file, line); ) {
            unsigned int index = line.find(',');
            string time = line.substr(0, index);
            string name = line.substr(index+1);

            entries.insert({ time, name });
        }
    }
    while (entries.size() > 5) {
        entries.erase(prev(entries.end()));
    }
    return entries;
}
void runLeaderBoard(const Config& config, const string& playerName, int total = 0, bool survived = false ) {
    unsigned int x = config.colCount*16;
    unsigned int y = config.rowCount*16 + 50;
    ostringstream oss;
    oss << setw(2) << setfill('0') << total/60 << ":" << setw(2) << setfill('0') << total%60;
    string timeString = oss.str();
    string leaderboardString;
    multimap<string, string> entries = leaderboardRead();

    int rank = 1;
    for (const auto& entry : entries) {
        if (survived) {
            if (entry.first == timeString && entry.second == playerName) {
                leaderboardString += to_string(rank) + ".\t" + entry.first + "\t" + entry.second + "*" + "\n\n";
            }
            else {
                leaderboardString += to_string(rank) + ".\t" + entry.first + "\t" + entry.second + "\n\n";

            }
        }
        else {
            leaderboardString += to_string(rank) + ".\t" + entry.first + "\t" + entry.second + "\n\n";
        }
        rank++;
    }


    sf::Font font("files/font.ttf");
    sf::Text leaderboardTitle(font,"LEADERBOARD", 20);
    leaderboardTitle.setFillColor(sf::Color::White);
    leaderboardTitle.setStyle(sf::Text::Bold | sf::Text::Underlined);
    setText(leaderboardTitle, static_cast<float>(x)/2, static_cast<float>(y)/2 -120);

    sf::Text leaderboardText(font,leaderboardString, 18);
    leaderboardText.setFillColor(sf::Color::White);
    leaderboardText.setStyle(sf::Text::Bold);
    setText(leaderboardText, static_cast<float>(x)/2, static_cast<float>(y)/2 + 20);





    sf::RenderWindow leaderboard_window(sf::VideoMode({x, y}), "Minesweeper", sf::Style::Close);
    while (leaderboard_window.isOpen()) {
        while (const std::optional event = leaderboard_window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                leaderboard_window.close();

            }
        }
        leaderboard_window.clear(sf::Color::Blue);
        leaderboard_window.draw(leaderboardTitle);
        leaderboard_window.draw(leaderboardText);
        leaderboard_window.display();
    }
}
bool leaderboardWrite(int total, const string& playerName) {
    ostringstream oss;
    oss << setw(2) << setfill('0') << total/60 << ":" << setw(2) << setfill('0') << total%60;
    string timeString = oss.str();
    multimap<string, string> entries = leaderboardRead();
    auto inserted = entries.insert({timeString, playerName});
    bool survived = true;
    if (entries.size() > 5) {
        auto worst = prev(entries.end());
        if (worst == inserted) {
            survived = false;
        }
        entries.erase(worst);
    }
    ofstream out("files/leaderboard.txt");
    for (const auto& entry : entries) {
        out << entry.first <<","<<entry.second<<endl;
    }


    return survived;
}
void runGame(const Config& config, string& playerName) {
    Board board(config);
    unsigned int gameY = (config.rowCount * 32) + 100;
    unsigned int gameX = (config.colCount * 32);
    bool gameOver = false;
    bool gamePause = false;
    bool wasPaused = false;
    bool won = false;
    bool lost = false;
    bool debug = false;
    int mineLeft;
    int ones;
    int tens;
    int hundreds;
    bool negative;
    bool madeLeaderboard = false;

    const sf::Texture faceHappy("files/images/face_happy.png");
    const sf::Texture faceLose("files/images/face_lose.png");
    const sf::Texture faceWin("files/images/face_win.png");
    const sf::Texture debugTexture("files/images/debug.png");
    const sf::Texture digitsTexture("files/images/digits.png");
    const sf::Texture flagTexture("files/images/flag.png");
    const sf::Texture leaderboardTexture("files/images/leaderboard.png");
    const sf::Texture mineTexture("files/images/mine.png");
    const sf::Texture number_1Texture("files/images/number_1.png");
    const sf::Texture number_2Texture("files/images/number_2.png");
    const sf::Texture number_3Texture("files/images/number_3.png");
    const sf::Texture number_4Texture("files/images/number_4.png");
    const sf::Texture number_5Texture("files/images/number_5.png");
    const sf::Texture number_6Texture("files/images/number_6.png");
    const sf::Texture number_7Texture("files/images/number_7.png");
    const sf::Texture number_8Texture("files/images/number_8.png");
    const sf::Texture pauseTexture("files/images/pause.png");
    const sf::Texture playTexture("files/images/play.png");
    const sf::Texture tile_hiddenTexture("files/images/tile_hidden.png");
    const sf::Texture tile_revealedTexture("files/images/tile_revealed.png");

    sf::Sprite face(faceHappy);
    face.setPosition({static_cast<float>(((config.colCount/2.0) * 32) -32),static_cast<float>(32 * (config.rowCount + 0.5))});
    sf::Sprite debugButton(debugTexture);
    debugButton.setPosition({static_cast<float>(config.colCount*32-304),static_cast<float>(32*(config.rowCount +0.5))});
    sf::Sprite leaderboard(leaderboardTexture);
    leaderboard.setPosition({static_cast<float>(config.colCount*32-176),static_cast<float>(32*(config.rowCount +0.5))});
    sf::Sprite play_pause(pauseTexture);
    play_pause.setPosition({static_cast<float>(config.colCount*32-240),static_cast<float>(32*(config.rowCount +0.5))});
    sf::Sprite tile(tile_hiddenTexture);

    sf::Sprite digit1(digitsTexture);
    digit1.setPosition({33,static_cast<float>(32 * (config.rowCount +0.5) + 16)});
    sf::Sprite digit2(digitsTexture);
    digit2.setPosition({54,static_cast<float>(32 * (config.rowCount +0.5) + 16)});
    sf::Sprite digit3(digitsTexture);
    digit3.setPosition({75,static_cast<float>(32 * (config.rowCount +0.5) + 16)});
    sf::Sprite digitNeg(digitsTexture);
    digitNeg.setPosition({12, static_cast<float>(32 * (config.rowCount +0.5) + 16)});

    sf::Sprite minute1(digitsTexture);
    minute1.setPosition({static_cast<float>(config.colCount *32-97),static_cast<float>(32*(config.rowCount +0.5)+16)});
    sf::Sprite minute2(digitsTexture);
    minute2.setPosition({static_cast<float>(config.colCount *32-76),static_cast<float>(32*(config.rowCount +0.5)+16)});
    sf::Sprite second1(digitsTexture);
    second1.setPosition({static_cast<float>(config.colCount *32-54),static_cast<float>(32*(config.rowCount +0.5)+16)});
    sf::Sprite second2(digitsTexture);
    second2.setPosition({static_cast<float>(config.colCount *32-33),static_cast<float>(32*(config.rowCount +0.5)+16)});

    sf::Clock clock;
    int bankedSeconds = 0;
    int total = 0;

    bool leaderboardOn = false;
    // create the window
    sf::RenderWindow gameWindow(sf::VideoMode({gameX, gameY}), "Minesweeper", sf::Style::Close);
    while (gameWindow.isOpen()) {
        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = gameWindow.pollEvent()) {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>()) {
                gameWindow.close();
            }
            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (!leaderboardOn) {
                    if (mouse->button == sf::Mouse::Button::Left) {
                        float x = mouse->position.x;
                        float y = mouse->position.y;
                        int mouseCol = static_cast<int>(x / 32);
                        int mouseRow = static_cast<int>(y / 32);
                        if (mouseRow < config.rowCount) {
                            if (!board.isRevealed(mouseRow, mouseCol) && !board.isFlagged(mouseRow, mouseCol) && !gameOver && !gamePause) {
                                if (board.isMine(mouseRow, mouseCol)) {
                                    board.reveal(mouseRow, mouseCol);
                                    gameOver = true;
                                    lost = true;
                                    bankedSeconds += static_cast<int>(clock.getElapsedTime().asSeconds());
                                }
                                else {
                                    board.revealCascade(mouseRow,mouseCol);
                                    won = board.checkWon();
                                    if (won) {
                                        gameOver = true;
                                        bankedSeconds += static_cast<int>(clock.getElapsedTime().asSeconds());
                                        madeLeaderboard = leaderboardWrite(bankedSeconds, playerName);
                                        leaderboardOn = true;
                                        wasPaused = true;
                                    }
                                }
                            }
                        }
                        if (debugButton.getGlobalBounds().contains({x, y}) && !gameOver && !gamePause) {
                            if (debug) {
                                debug = false;
                            }
                            else {
                                debug = true;
                            }
                        }
                        if (face.getGlobalBounds().contains({x, y}) ) {
                            board.randomizeMines();
                            lost = false;
                            won = false;
                            gameOver = false;
                            gamePause = false;
                            madeLeaderboard = false;
                            debug = false;
                            bankedSeconds = 0;
                            clock.restart();
                        }
                        if (play_pause.getGlobalBounds().contains({x, y}) && !won && !lost ) {
                            if (gamePause == false) {
                                gamePause = true;
                                bankedSeconds += static_cast<int>(clock.getElapsedTime().asSeconds());
                            }
                            else {
                                gamePause = false;
                                clock.restart();
                            }
                        }
                        if (leaderboard.getGlobalBounds().contains({x, y}) ) {
                            wasPaused = gamePause;
                            if (!gamePause) {
                                bankedSeconds += static_cast<int>(clock.getElapsedTime().asSeconds());
                            }
                            leaderboardOn = true;
                            gamePause = true;
                        }
                    }
                    if (mouse->button == sf::Mouse::Button::Right) {
                        int x = mouse->position.x;
                        int y = mouse->position.y;
                        int mouseCol = x / 32;
                        int mouseRow = y / 32;
                        if (mouseRow < config.rowCount) {
                            if (!board.isRevealed(mouseRow, mouseCol) && !board.isFlagged(mouseRow, mouseCol) && !gameOver && !gamePause) {
                                board.flag(mouseRow, mouseCol);
                            }
                            else if (board.isFlagged(mouseRow, mouseCol) && !gameOver && !gamePause) {
                                board.unflag(mouseRow, mouseCol);
                            }
                        }
                    }
                }
            }
        }
        // window background fill
        gameWindow.clear(sf::Color::White);
        // draw
        total = bankedSeconds;
        if (!gamePause && !gameOver) {
            total+= static_cast<int>(clock.getElapsedTime().asSeconds());
        }
        int mins1 = ((total / 60)/10);
        int mins2 = ((total / 60)%10);
        int sec1 = (total%60)/10;
        int sec2 = (total%60)%10;
        minute1.setTextureRect(sf::IntRect({21 * mins1, 0}, {21, 32}));
        minute2.setTextureRect(sf::IntRect({21 * mins2, 0}, {21, 32}));
        second1.setTextureRect(sf::IntRect({21 * sec1, 0}, {21, 32}));
        second2.setTextureRect(sf::IntRect({21 * sec2, 0}, {21, 32}));
        gameWindow.draw(minute1);
        gameWindow.draw(minute2);
        gameWindow.draw(second1);
        gameWindow.draw(second2);

        mineLeft = board.getMinesLeft();
        ones = abs(mineLeft%10);
        tens = abs(mineLeft/10)%10;
        hundreds = abs(mineLeft/100)%10;
        negative = mineLeft < 0;
        if (negative) {
            digitNeg.setTextureRect(sf::IntRect({21 * 10, 0}, {21, 32}));
            gameWindow.draw(digitNeg);
        }
        digit1.setTextureRect(sf::IntRect({21 * hundreds, 0}, {21, 32}));
        digit2.setTextureRect(sf::IntRect({21 * tens, 0}, {21, 32}));
        digit3.setTextureRect(sf::IntRect({21 * ones, 0}, {21, 32}));
        gameWindow.draw(digit1);
        gameWindow.draw(digit2);
        gameWindow.draw(digit3);
        if (lost) {
            face.setTexture(faceLose);
        }
        else if (won) {
            face.setTexture(faceWin);
        }
        else {
            face.setTexture(faceHappy);
        }
        gameWindow.draw(face);
        gameWindow.draw(debugButton);
        gameWindow.draw(leaderboard);
        if (gamePause) {
            play_pause.setTexture(playTexture);
        }
        else {
            play_pause.setTexture(pauseTexture);
        }
        gameWindow.draw(play_pause);
        for (int x = 0; x < config.colCount; x++) {
            for (int y = 0; y < config.rowCount; y++) {
                tile.setTexture(tile_revealedTexture);
                tile.setPosition({static_cast<float>(x * 32),static_cast<float>(y * 32)});
                gameWindow.draw(tile);
            }
        }
        for (int x = 0; x < config.colCount; x++) {
            for (int y = 0; y < config.rowCount; y++) {
                if (lost && board.isMine(y,x) ) {
                    tile.setTexture(mineTexture);
                }
                else if ((!board.isRevealed(y,x) && board.isFlagged(y,x)) || (won && board.isMine(y,x))) {
                    tile.setTexture(tile_hiddenTexture);
                    tile.setPosition({static_cast<float>(x * 32),static_cast<float>(y * 32)});
                    gameWindow.draw(tile);
                    tile.setTexture(flagTexture);
                }
                else if (debug && board.isMine(y,x) ) {
                    tile.setTexture(mineTexture);
                }
                else if (board.isRevealed(y,x) && !board.isMine(y,x)) {
                    int num = board.getNumber(y,x);
                    if (num == 0) {
                        tile.setTexture(tile_revealedTexture);
                    }
                    else if (num == 1) {
                        tile.setTexture(number_1Texture);
                    }
                    else if (num == 2) {
                        tile.setTexture(number_2Texture);
                    }
                    else if (num == 3) {
                        tile.setTexture(number_3Texture);
                    }
                    else if (num == 4) {
                        tile.setTexture(number_4Texture);
                    }
                    else if (num == 5) {
                        tile.setTexture(number_5Texture);
                    }
                    else if (num == 6) {
                        tile.setTexture(number_6Texture);
                    }
                    else if (num == 7) {
                        tile.setTexture(number_7Texture);
                    }
                    else if (num == 8) {
                        tile.setTexture(number_8Texture);
                    }
                }

                else {
                    tile.setTexture(tile_hiddenTexture);
                }
                if (gamePause && !won && !lost) {
                    tile.setTexture(tile_revealedTexture);
                }
                tile.setPosition({static_cast<float>(x * 32),static_cast<float>(y * 32)});
                gameWindow.draw(tile);
            }
        }

        // end the current frame
        gameWindow.display();
        if (leaderboardOn) {
            runLeaderBoard(config, playerName, total, madeLeaderboard);
            while (const std::optional discard = gameWindow.pollEvent()) {}
            gamePause = wasPaused;
            if (!gamePause) {
                clock.restart();
            }
            leaderboardOn = false;

        }
    }
}
int main() {
    Config config;
    string playerName;
    if (runWelcome(config, playerName)) {
        runGame(config, playerName);
    }

}