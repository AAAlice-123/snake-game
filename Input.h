#pragma once

#include "Snake.h"

struct InputEvent
{
    Direction direction = Direction::Stop;
    bool toggleMode = false;
    bool quitRound = false;
    bool restart = false;
    bool exitGame = false;
};

class Input
{
public:
    static InputEvent PollInGame();
    static InputEvent PollGameOver();
};
