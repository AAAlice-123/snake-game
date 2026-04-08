#pragma once

#include <string>
#include <vector>

#include "gameplay/Snake.h"

struct SaveData
{
    int score = 0;
    Direction direction = Direction::Stop;
    Point food{1, 1};
    std::vector<Point> segments;
};

class SaveSystem
{
public:
    explicit SaveSystem(std::string fileName = "save.dat");

    int LoadHighScore() const;
    void SaveHighScore(int score) const;
    bool LoadGame(SaveData& data) const;
    void SaveGame(const SaveData& data) const;

private:
    std::string fileName_;
};
