#ifndef GAME_H
#define GAME_H

#include <ncurses.h>
#include <string>
#include <vector>

#include "snake.h"

class Game
{
public:
    Game();
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void startGame();

private:
    void createWindows();
    void destroyWindows();
    void drawStaticPanels() const;
    void drawGame() const;
    void drawSidePanel() const;
    void drawLeaderboard() const;
    void initializeGame();
    void placeFood();
    void handleInput();
    bool runGame();
    bool showRestartMenu() const;
    void updateDifficulty();
    void loadLeaderboard();
    void saveLeaderboard() const;
    void updateLeaderboard();

    int mScreenWidth;
    int mScreenHeight;
    int mBoardWidth;
    int mBoardHeight;

    WINDOW* mInfoWindow;
    WINDOW* mBoardWindow;
    WINDOW* mSideWindow;

    Snake mSnake;
    SnakeBody mFood;
    std::vector<int> mLeaderboard;

    int mScore;
    int mLevel;
    int mDelayMs;
    bool mRunning;

    static const int kInfoHeight = 5;
    static const int kSideWidth = 22;
    static const int kInitialSnakeLength = 3;
    static const int kLeaderboardSize = 5;
    static const char kSnakeSymbol = '@';
    static const char kFoodSymbol = '$';
    static const char* kLeaderboardFile;
};

#endif
