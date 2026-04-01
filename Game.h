#pragma once

#include "Food.h"
#include "Input.h"
#include "Renderer.h"
#include "SaveSystem.h"
#include "Snake.h"

class Game
{
public:
    Game();
    int Run();

private:
    static constexpr int kBoardWidth = 20;
    static constexpr int kBoardHeight = 20;
    static constexpr int kFrameDelayMs = 120;

    Snake snake_;
    Food food_;
    Renderer renderer_;
    SaveSystem saveSystem_;

    int score_;
    int highScore_;
    bool isGameOver_;
    bool running_;

    void StartRound();
    void Update();
    void HandleDirectionChange(Direction newDirection);
    bool IsOpposite(Direction current, Direction next) const;
};
