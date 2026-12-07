#include "game.h"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <functional>
#include <stdexcept>
#include <thread>

const char* Game::kLeaderboardFile = "record.dat";
const int Game::kInfoHeight;
const int Game::kSideWidth;
const int Game::kInitialSnakeLength;
const int Game::kLeaderboardSize;
const char Game::kSnakeSymbol;
const char Game::kFoodSymbol;

Game::Game()
    : mScreenWidth(0),
      mScreenHeight(0),
      mBoardWidth(0),
      mBoardHeight(0),
      mInfoWindow(NULL),
      mBoardWindow(NULL),
      mSideWindow(NULL),
      mLeaderboard(kLeaderboardSize, 0),
      mScore(0),
      mLevel(1),
      mDelayMs(140),
      mRunning(false)
{
    std::srand(static_cast<unsigned int>(std::time(NULL)));

    if (initscr() == NULL)
        throw std::runtime_error("Unable to initialize ncurses.");

    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);

    getmaxyx(stdscr, mScreenHeight, mScreenWidth);

    if (mScreenWidth < 55 || mScreenHeight < 24)
    {
        endwin();
        throw std::runtime_error(
            "Terminal is too small. Please use at least 55 columns x 24 rows."
        );
    }

    mBoardWidth = mScreenWidth - kSideWidth;
    mBoardHeight = mScreenHeight - kInfoHeight;

    createWindows();
    loadLeaderboard();
}

Game::~Game()
{
    destroyWindows();
    endwin();
}

void Game::createWindows()
{
    mInfoWindow = newwin(kInfoHeight, mScreenWidth, 0, 0);
    mBoardWindow = newwin(mBoardHeight, mBoardWidth, kInfoHeight, 0);
    mSideWindow = newwin(
        mBoardHeight, kSideWidth, kInfoHeight, mBoardWidth
    );

    if (!mInfoWindow || !mBoardWindow || !mSideWindow)
    {
        destroyWindows();
        endwin();
        throw std::runtime_error("Unable to create terminal windows.");
    }
}

void Game::destroyWindows()
{
    if (mInfoWindow) { delwin(mInfoWindow); mInfoWindow = NULL; }
    if (mBoardWindow) { delwin(mBoardWindow); mBoardWindow = NULL; }
    if (mSideWindow) { delwin(mSideWindow); mSideWindow = NULL; }
}

void Game::drawStaticPanels() const
{
    werase(mInfoWindow);
    box(mInfoWindow, 0, 0);
    mvwprintw(mInfoWindow, 1, 2, "VIKAS TIWARI  |  CONSOLE SNAKE");
    mvwprintw(mInfoWindow, 2, 2, "Eat the food, grow longer, and avoid the walls!");
    mvwprintw(mInfoWindow, 3, 2, "C++11  |  ncurses  |  Local high-score board");

    werase(mSideWindow);
    box(mSideWindow, 0, 0);
    mvwprintw(mSideWindow, 1, 2, "CONTROLS");
    mvwprintw(mSideWindow, 3, 2, "W / Up    : Up");
    mvwprintw(mSideWindow, 4, 2, "S / Down  : Down");
    mvwprintw(mSideWindow, 5, 2, "A / Left  : Left");
    mvwprintw(mSideWindow, 6, 2, "D / Right : Right");
    mvwprintw(mSideWindow, 8, 2, "P : Pause");
    mvwprintw(mSideWindow, 9, 2, "Q : Quit");
    mvwprintw(mSideWindow, 11, 2, "SCORE");
    mvwprintw(mSideWindow, 13, 2, "LEVEL");
    mvwprintw(mSideWindow, 15, 2, "HIGH SCORES");

    wrefresh(mInfoWindow);
    wrefresh(mSideWindow);
}

void Game::drawLeaderboard() const
{
    // Keep the side panel safe on shorter terminal windows.
    const int visibleScores = std::max(0, std::min(kLeaderboardSize, mBoardHeight - 16));
    for (int i = 0; i < visibleScores; ++i)
        mvwprintw(mSideWindow, 16 + i, 2, "%d. %d", i + 1, mLeaderboard[i]);

    wrefresh(mSideWindow);
}

void Game::drawSidePanel() const
{
    mvwprintw(mSideWindow, 12, 2, "%-12d", mScore);
    mvwprintw(mSideWindow, 14, 2, "%-12d", mLevel);
    drawLeaderboard();
}

void Game::drawGame() const
{
    werase(mBoardWindow);
    box(mBoardWindow, 0, 0);

    const std::vector<SnakeBody>& body = mSnake.getBody();
    for (std::size_t i = 0; i < body.size(); ++i)
    {
        const char symbol = (i == 0) ? '@' : 'o';
        mvwaddch(mBoardWindow, body[i].getY(), body[i].getX(), symbol);
    }

    mvwaddch(mBoardWindow, mFood.getY(), mFood.getX(), kFoodSymbol);
    wrefresh(mBoardWindow);
    drawSidePanel();
}

void Game::initializeGame()
{
    mScore = 0;
    mLevel = 1;
    mDelayMs = 140;
    mSnake.reset(mBoardWidth, mBoardHeight, kInitialSnakeLength);
    placeFood();
    drawStaticPanels();
    drawLeaderboard();
    drawGame();
}

void Game::placeFood()
{
    std::vector<SnakeBody> emptyCells;

    for (int y = 1; y < mBoardHeight - 1; ++y)
    {
        for (int x = 1; x < mBoardWidth - 1; ++x)
        {
            if (!mSnake.occupies(x, y))
                emptyCells.push_back(SnakeBody(x, y));
        }
    }

    if (emptyCells.empty())
    {
        mRunning = false;
        mFood = SnakeBody(-1, -1);
        return;
    }

    const std::size_t index =
        static_cast<std::size_t>(std::rand()) % emptyCells.size();
    mFood = emptyCells[index];
}

void Game::handleInput()
{
    const int key = getch();

    switch (key)
    {
        case 'w': case 'W': case KEY_UP:
            mSnake.changeDirection(Direction::Up);
            break;
        case 's': case 'S': case KEY_DOWN:
            mSnake.changeDirection(Direction::Down);
            break;
        case 'a': case 'A': case KEY_LEFT:
            mSnake.changeDirection(Direction::Left);
            break;
        case 'd': case 'D': case KEY_RIGHT:
            mSnake.changeDirection(Direction::Right);
            break;
        case 'q': case 'Q':
            mRunning = false;
            break;
        case 'p': case 'P':
            nodelay(stdscr, FALSE);
            mvwprintw(mBoardWindow, 2, 2, "PAUSED - Press any key to continue");
            wrefresh(mBoardWindow);
            getch();
            nodelay(stdscr, TRUE);
            break;
        default:
            break;
    }
}

void Game::updateDifficulty()
{
    mLevel = 1 + mScore / 5;
    mDelayMs = std::max(45, 140 - (mLevel - 1) * 12);
}

bool Game::runGame()
{
    mRunning = true;

    while (mRunning)
    {
        handleInput();
        if (!mRunning)
            break;

        const bool ateFood = mSnake.moveForward(mFood);

        if (mSnake.checkCollision(mBoardWidth, mBoardHeight))
            return true;

        if (ateFood)
        {
            ++mScore;
            updateDifficulty();
            placeFood();

            if (mFood.getX() < 0)
                return false;
        }

        drawGame();
        std::this_thread::sleep_for(
            std::chrono::milliseconds(mDelayMs)
        );
    }

    return false;
}

void Game::loadLeaderboard()
{
    std::ifstream input(kLeaderboardFile);
    if (!input)
        return;

    for (int i = 0; i < kLeaderboardSize; ++i)
    {
        int value = 0;
        if (!(input >> value))
            break;
        mLeaderboard[i] = std::max(0, value);
    }

    std::sort(mLeaderboard.begin(), mLeaderboard.end(), std::greater<int>());
}

void Game::saveLeaderboard() const
{
    std::ofstream output(kLeaderboardFile, std::ios::trunc);
    if (!output)
        return;

    for (int i = 0; i < kLeaderboardSize; ++i)
        output << mLeaderboard[i] << '\n';
}

void Game::updateLeaderboard()
{
    mLeaderboard.push_back(mScore);
    std::sort(mLeaderboard.begin(), mLeaderboard.end(), std::greater<int>());
    mLeaderboard.resize(kLeaderboardSize);
    saveLeaderboard();
}

bool Game::showRestartMenu() const
{
    nodelay(stdscr, FALSE);

    const int width = 34;
    const int height = 9;
    const int startY = (mScreenHeight - height) / 2;
    const int startX = (mScreenWidth - width) / 2;

    WINDOW* menu = newwin(height, width, startY, startX);
    if (!menu)
    {
        nodelay(stdscr, TRUE);
        return false;
    }

    keypad(menu, TRUE);
    int selected = 0;
    bool done = false;
    bool restart = false;

    while (!done)
    {
        werase(menu);
        box(menu, 0, 0);
        mvwprintw(menu, 1, 2, "GAME OVER");
        mvwprintw(menu, 2, 2, "Your score: %d", mScore);

        if (selected == 0) wattron(menu, A_REVERSE);
        mvwprintw(menu, 4, 3, "  Play Again  ");
        if (selected == 0) wattroff(menu, A_REVERSE);

        if (selected == 1) wattron(menu, A_REVERSE);
        mvwprintw(menu, 5, 3, "  Quit        ");
        if (selected == 1) wattroff(menu, A_REVERSE);

        mvwprintw(menu, 7, 2, "Use arrows/W-S and Enter");
        wrefresh(menu);

        const int key = wgetch(menu);
        if (key == KEY_UP || key == 'w' || key == 'W')
            selected = 0;
        else if (key == KEY_DOWN || key == 's' || key == 'S')
            selected = 1;
        else if (key == 10 || key == 13 || key == KEY_ENTER || key == ' ')
        {
            restart = (selected == 0);
            done = true;
        }
        else if (key == 'q' || key == 'Q' || key == 27)
        {
            restart = false;
            done = true;
        }
    }

    delwin(menu);
    nodelay(stdscr, TRUE);
    return restart;
}

void Game::startGame()
{
    bool playAgain = true;

    while (playAgain)
    {
        initializeGame();
        const bool gameOver = runGame();
        updateLeaderboard();

        if (!gameOver)
            break;

        playAgain = showRestartMenu();
    }
}
