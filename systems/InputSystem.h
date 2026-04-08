#pragma once
#include "gameplay/Snake.h"

struct InputEvent {
    bool hasInput = false;
    Direction direction = Direction::Stop;
    bool toggleMode = false;
    bool quitRound = false;
    bool restart = false;
    bool exitGame = false;
    bool pause = false;
    bool changeSpeed = false;
};

class InputSystem {
public:
    static bool IsOpposite(Direction d1, Direction d2);
    static InputEvent PollRunning(Direction currentDir);
    static InputEvent PollPaused();
    static InputEvent PollGameOver();
    static InputEvent PollMenu();
private:
    static InputEvent ReadSingleKey(bool isBlocking);
};
