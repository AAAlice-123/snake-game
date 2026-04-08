#pragma once

enum class GameState {
    MENU,
    RUNNING,
    PAUSED,
    GAME_OVER,
    EXIT
};

class StateMachine {
public:
    StateMachine();
    GameState GetCurrentState() const;
    void SetState(GameState newState);
private:
    GameState currentState;
};
