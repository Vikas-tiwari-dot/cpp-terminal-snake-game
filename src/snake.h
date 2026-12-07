#ifndef SNAKE_H
#define SNAKE_H

#include <vector>

enum class Direction
{
    Up,
    Down,
    Left,
    Right
};

class SnakeBody
{
public:
    SnakeBody();
    SnakeBody(int x, int y);

    int getX() const;
    int getY() const;
    bool operator==(const SnakeBody& other) const;

private:
    int mX;
    int mY;
};

class Snake
{
public:
    Snake();

    void reset(int boardWidth, int boardHeight, int initialLength);
    bool changeDirection(Direction newDirection);
    bool moveForward(const SnakeBody& food);
    bool checkCollision(int boardWidth, int boardHeight) const;
    bool occupies(int x, int y) const;

    const std::vector<SnakeBody>& getBody() const;
    int getLength() const;

private:
    SnakeBody nextHead() const;
    bool isOpposite(Direction first, Direction second) const;

    Direction mDirection;
    std::vector<SnakeBody> mBody;
};

#endif
