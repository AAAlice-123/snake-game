#pragma once

#include <chrono>
#include <string>

#include "StateMachine.h"
#include "systems/TimeSystem.h"
#include "systems/RenderSystem.h"
#include "systems/InputSystem.h"
#include "gameplay/Snake.h"
#include "gameplay/Food.h"
#include "persistence/SaveSystem.h"

class GameLoop {
public:
    GameLoop();
    int Run();

private:
    void processInput();
    void update();
    void render();
    void SyncDynamicDifficulty();
    std::wstring CurrentDifficultyText() const;
    std::wstring CurrentStateText() const;
    
    void StartRound();
    void HandleInputRunning(const InputEvent& event);
    
    bool isRunning;
    int score;
    int highScore;
    int fruitsEaten;
    
    StateMachine stateMachine;
    TimeSystem timeSystem;
    Renderer renderer;
    SaveSystem saveSystem;
    Snake snake;
    Food food;
    std::chrono::steady_clock::time_point lastFrameTime;
};
