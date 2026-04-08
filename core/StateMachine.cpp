#include "StateMachine.h"

StateMachine::StateMachine() : currentState(GameState::MENU) {}

GameState StateMachine::GetCurrentState() const {
    return currentState;
}

void StateMachine::SetState(GameState newState) {
    currentState = newState;
}
