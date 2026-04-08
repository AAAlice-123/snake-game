#pragma once
#include <chrono>

enum class Difficulty {
    LOW,
    MEDIUM,
    HIGH
};

class TimeSystem {
public:
    TimeSystem();

    // Delta-time accumulation: add elapsed frame time.
    void AddDeltaMs(double deltaMs);

    // Fixed-step update consumption.
    bool ConsumeTick();
    
    // Resets the timer
    void ResetTimer();
    
    // Sets current difficulty
    void SetDifficulty(Difficulty diff);
    Difficulty GetDifficulty() const;
    int GetTickIntervalMs() const;

private:
    Difficulty difficulty;
    int tickIntervalMs;
    double accumulatedMs;
    void UpdateTickInterval();
};
