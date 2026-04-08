#include "TimeSystem.h"

TimeSystem::TimeSystem() : difficulty(Difficulty::LOW), accumulatedMs(0.0) {
    UpdateTickInterval();
    ResetTimer();
}

void TimeSystem::AddDeltaMs(double deltaMs) {
    if (deltaMs <= 0.0) {
        return;
    }
    accumulatedMs += deltaMs;
}

bool TimeSystem::ConsumeTick() {
    if (accumulatedMs >= static_cast<double>(tickIntervalMs)) {
        accumulatedMs -= static_cast<double>(tickIntervalMs);
        return true;
    }
    return false;
}

void TimeSystem::ResetTimer() {
    accumulatedMs = 0.0;
}

void TimeSystem::SetDifficulty(Difficulty diff) {
    difficulty = diff;
    UpdateTickInterval();
}

Difficulty TimeSystem::GetDifficulty() const {
    return difficulty;
}

int TimeSystem::GetTickIntervalMs() const {
    return tickIntervalMs;
}

void TimeSystem::UpdateTickInterval() {
    switch (difficulty) {
        case Difficulty::LOW:
            tickIntervalMs = 200;
            break;
        case Difficulty::MEDIUM:
            tickIntervalMs = 120;
            break;
        case Difficulty::HIGH:
            tickIntervalMs = 60;
            break;
    }
}
