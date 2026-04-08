#pragma once

#include "Snake.h"

class Food
{
public:
    Food(int boardWidth, int boardHeight);

    void Respawn(const Snake& snake);
    void SetPosition(int x, int y);
    Point Position() const;

private:
    int boardWidth_;
    int boardHeight_;
    Point position_;
};
