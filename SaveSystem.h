#pragma once

#include <string>

class SaveSystem
{
public:
    explicit SaveSystem(std::string fileName = "save.dat");

    int LoadHighScore() const;
    void SaveHighScore(int score) const;

private:
    std::string fileName_;
};
