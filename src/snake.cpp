#include "snake.h"

SnakeBody::SnakeBody() : mX(0), mY(0) {}

SnakeBody::SnakeBody(int x, int y) : mX(x), mY(y) {}

int SnakeBody::getX() const { return mX; }
int SnakeBody::getY() const { return mY; }

bool SnakeBody::operator==(const SnakeBody& other) const
{
    return mX == other.mX && mY == other.mY;
}

Snake::Snake() : mDirection(Direction::Right) {}

void Snake::reset(int boardWidth, int boardHeight, int initialLength)
{
    mBody.clear();
    mDirection = Direction::Right;

    const int safeLength = (boardWidth - 2 < initialLength)
        ? boardWidth - 2 : initialLength;
    const int centerX = boardWidth / 2;
    const int centerY = boardHeight / 2;

    for (int i = 0; i < safeLength; ++i)
        mBody.push_back(SnakeBody(centerX - i, centerY));
}

bool Snake::isOpposite(Direction first, Direction second) const
{
    return (first == Direction::Up && second == Direction::Down) ||
           (first == Direction::Down && second == Direction::Up) ||
           (first == Direction::Left && second == Direction::Right) ||
           (first == Direction::Right && second == Direction::Left);
}

bool Snake::changeDirection(Direction newDirection)
{
    if (mBody.size() > 1 && isOpposite(mDirection, newDirection))
        return false;

    mDirection = newDirection;
    return true;
}

SnakeBody Snake::nextHead() const
{
    const int x = mBody.front().getX();
    const int y = mBody.front().getY();

    switch (mDirection)
    {
        case Direction::Up:    return SnakeBody(x, y - 1);
        case Direction::Down:  return SnakeBody(x, y + 1);
        case Direction::Left:  return SnakeBody(x - 1, y);
        case Direction::Right: return SnakeBody(x + 1, y);
    }

    return SnakeBody(x, y);
}

bool Snake::moveForward(const SnakeBody& food)
{
    const SnakeBody newHead = nextHead();
    const bool ateFood = (newHead == food);

    // Moving into the current tail cell is legal when the tail moves away.
    const std::size_t checkCount = ateFood ? mBody.size() : mBody.size() - 1;
    for (std::size_t i = 0; i < checkCount; ++i)
    {
        if (mBody[i] == newHead)
        {
            mBody.insert(mBody.begin(), newHead);
            return ateFood;
        }
    }

    mBody.insert(mBody.begin(), newHead);
    if (!ateFood)
        mBody.pop_back();

    return ateFood;
}

bool Snake::checkCollision(int boardWidth, int boardHeight) const
{
    if (mBody.empty())
        return true;

    const SnakeBody& head = mBody.front();
    if (head.getX() <= 0 || head.getX() >= boardWidth - 1 ||
        head.getY() <= 0 || head.getY() >= boardHeight - 1)
        return true;

    for (std::size_t i = 1; i < mBody.size(); ++i)
    {
        if (mBody[i] == head)
            return true;
    }

    return false;
}

bool Snake::occupies(int x, int y) const
{
    const SnakeBody point(x, y);
    for (std::size_t i = 0; i < mBody.size(); ++i)
    {
        if (mBody[i] == point)
            return true;
    }
    return false;
}

const std::vector<SnakeBody>& Snake::getBody() const { return mBody; }
int Snake::getLength() const { return static_cast<int>(mBody.size()); }
