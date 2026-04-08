#include "Food.h"

#include <cstdlib>

Food::Food(int boardWidth, int boardHeight)
    : boardWidth_(boardWidth), boardHeight_(boardHeight), position_{1, 1}
{
}

void Food::Respawn(const Snake& snake)
{
    int x = 1;
    int y = 1;
    do
    {
        x = std::rand() % (boardWidth_ - 2) + 1;
        y = std::rand() % (boardHeight_ - 2) + 1;
    } while (snake.Occupies(x, y));

    position_ = {x, y};
}

void Food::SetPosition(int x, int y)
{
    position_ = {x, y};
}

Point Food::Position() const
{
    return position_;
}
