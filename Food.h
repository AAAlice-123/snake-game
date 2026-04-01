#pragma once

#include "Snake.h"

class Food
{
public:
    Food(int boardWidth, int boardHeight);

    void Respawn(const Snake& snake);
    Point Position() const;

private:
    int boardWidth_;
    int boardHeight_;
    Point position_;
};
