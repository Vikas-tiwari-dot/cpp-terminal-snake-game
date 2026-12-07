#include "snake.h"

#include <cassert>
#include <iostream>

int main()
{
    Snake snake;
    snake.reset(30, 20, 3);

    assert(snake.getLength() == 3);
    assert(snake.getBody().front() == SnakeBody(15, 10));

    // Eating food grows the snake by one segment.
    assert(snake.moveForward(SnakeBody(16, 10)));
    assert(snake.getLength() == 4);

    // A direct 180-degree turn is rejected.
    assert(snake.changeDirection(Direction::Down));
    assert(!snake.changeDirection(Direction::Up));

    // A normal move does not grow the snake.
    assert(!snake.moveForward(SnakeBody(1, 1)));
    assert(snake.getLength() == 4);
    assert(!snake.checkCollision(30, 20));

    // Moving into the wall is detected.
    for (int i = 0; i < 20 && !snake.checkCollision(30, 20); ++i)
        snake.moveForward(SnakeBody(1, 1));

    assert(snake.checkCollision(30, 20));

    std::cout << "All Snake logic tests passed." << std::endl;
    return 0;
}
